#include <CreateBarcode.h>
#include <ReadBarcode.h>
#include <cstring>

#ifdef _WIN32
#define API __declspec(dllexport)
#else
#define API __attribute__((visibility("default")))
#endif

using namespace ZXing;
using Format = BarcodeFormat;
using Byte = unsigned char;
static constexpr Format formats[] = {Format::QRCode, Format::DataMatrix, Format::Code128,
    Format::EAN8, Format::EAN13, Format::UPCA, Format::UPCE};

// Preserve exact modules. The caller adds margins and performs integer scaling.
extern "C" API int moi_codes_make(int format, const Byte* text, int length, int ec,
                                  Byte* out, int cap, int* size) noexcept {
    if (format < 0 || format >= 7 || length < 1 || length > 4096 || ec < 0 || ec > 3) return 0;
    try {
        // ZXing's built-in writer maps 1/3/5/7 to L/M/Q/H.
        const std::string options = format ? "" : "ecLevel=" + std::to_string(ec*2+1);
        auto code = CreateBarcodeFromText(std::string_view(reinterpret_cast<const char*>(text), length),
                                          CreatorOptions(formats[format], options));
        auto image = code.symbol();
        int w = image.width(), h = image.height();
        if (w < 1 || h < 1 || w > cap/h) return 0;
        for (int y = 0; y < h; ++y)
            // symbol() is a luminance image. Zero marks a dark module.
            for (int x = 0; x < w; ++x) out[y*w+x] = *image.data(x,y) == 0;
        size[0] = w;
        size[1] = h;
        return 1;
    } catch (...) { return 0; }
}

// The scalar result is the number of UTF-8 bytes. Zero means no recognized code.
extern "C" API int moi_codes_read(const Byte* src, int n, int w, int h, int stride,
                                  int channels, Byte* text, int cap, int* kind) noexcept {
    if (h <= 0 || w <= 0 || w > 2097152/h || (channels != 1 && channels != 4) ||
        stride < channels*w || stride > n/h || cap < 1) return -1;
    try {
        auto view = ImageView(src,w,h,channels == 1 ? ImageFormat::Lum : ImageFormat::RGBA,stride);
        auto settings = ReaderOptions().formats(Format::QRCode | Format::DataMatrix | Format::Code128 |
                                                Format::EAN13 | Format::EAN8 | Format::UPCA | Format::UPCE);
        auto code = ReadBarcode(view, settings);
        if (!code.isValid()) return 0;
        auto value = code.text(TextMode::Plain);
        auto detected = code.format();
        if (detected == Format::UPCE) value = code.extra(BarcodeExtra::UPCE);
        // UPC-A and a leading-zero EAN-13 have identical bars.
        if (detected == Format::EAN13 && value.size() == 13 && value.front() == '0') {
            detected = Format::UPCA;
            value.erase(0,1);
        }
        if (value.size() > static_cast<size_t>(cap)) return -1;
        for (int i = 0; i < 7; ++i) {
            if (detected != formats[i] && !(i == 0 && code.symbology() == Format::QRCode)) continue;
            *kind = i;
            std::memcpy(text,value.data(),value.size());
            return static_cast<int>(value.size());
        }
        return 0;
    } catch (...) { return -1; }
}
