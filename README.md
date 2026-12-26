# moi-barcode

Generate and scan QR, Data Matrix, Code 128, EAN-8, EAN-13, UPC-A and UPC-E as canvas bitmaps or camera frames. Install `moi add moi-barcode@0.1.0` with moi 2.9.x or later in the 2.x series.

The original moi 2.9.0 installer predates this package. If your SDK snapshot lacks this pin, install it from the [live registry](https://moi-meta.github.io/moi-registry/?package=moi-barcode).

```sh
moi add moi-barcode@0.1.0 --registry https://moi-meta.github.io/moi-registry/registry-sdk2.json
```

```scheme
(import
  moi-barcode:barcode
  moi/canvas)

(defn badge [url]
  (barcode/make-code :qr url 6 #x182230 #xffffff :high))

(defn scan [image]
  (barcode/read-code image))
```

| Procedure | Behavior |
| --- | --- |
| `make-code` | Render a symbol in whole modules with a protected quiet zone. Default module size is four pixels. A canvas bitmap. Raises for unsupported text, unsafe dimensions, invalid checksums or options. |
| `read-code` | Read the first supported symbol from a canvas bitmap without using a file. A vector of format symbol and decoded text, or #f when no supported code is detected. |
| `read-frame` | Scan a bytevector containing RGBA8 or grayscale rows, including padded camera frames. A vector of format and text or #f if no symbol is present. Raises for invalid dimensions or packing. |
| `read-preview` | On the render thread, capture the current camera preview at the requested pixel size and scan it once. Your app opens, updates and closes the camera. A vector of format and text, or #f for no frame or no code. |

## Output and scanning

Pass one of `:qr`, `:data-matrix`, `:code128`, `:ean8`, `:ean13`, `:upca` or `:upce`. Supply full retail digits including the check digit. A leading-zero EAN-13 reads back as UPC-A because the patterns coincide. Use printable ASCII for Code 128, at most 80 characters. Matrix symbols accept text within the selected format's capacity. QR levels are `:low`, `:medium` (default), `:quartile` and `:high`.

After the text you can specify pixels per module, then both RGB colors, then the correction level, then quiet modules. Use high contrast. Keep at least 4 blank modules on each side of QR, 2 for Data Matrix and 12 for linear codes. The bitmap includes this space. Display at native resolution or a whole-number multiple. Up to 2,097,152 pixels.

To scan camera input, import `moi/camera` in the app, request permission and open the device. After `camera/update!` reports a frame, call `(barcode/read-preview (camera/width) (camera/height))` on the drawing thread. This reads pixels synchronously, so limit scanning to requested samples. Release the camera with `camera/close!`. For a raw camera feed, use `(barcode/read-frame bytes width height stride :gray)` or `:rgba`, with complete rows including padding up to 16 MiB. Ordinary barcode generation needs no camera permission. Treat decoded text as untrusted input.

## Verification

Run `moi test --suite package-probe --source ../moi-barcode` from the SDK checkout. [Engine builds](engine/CMakeLists.txt) pin ZXing-C++ 3.2.2, using its built-in encoders. Desktop tests decode final pixels for each format. The runtime archives include the applicable notices. The package targets Windows x64, Linux x64, Intel and Apple silicon macOS, Android ARM64 and Android x86-64.
