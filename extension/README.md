# piss_loader extension

Chrome extension bridging to `piss.exe` via native messaging.

## Files

| file | role |
|------|------|
| `manifest.json` | MV3 manifest, nativeMessaging permission |
| `piss.js` | service worker: connects the host, console.logs every received frame |
| `piss_content.js` | content script, page-facing `window.piss` |
| `com.piss.loader.json` | host manifest; `path` is relative: `piss.exe` |
| `install.bat` | registers the host manifest for chrome/chromium/brave/edge |
| `uninstall.bat` | removes the host manifest |

## Setup

1. Place `piss.exe` in `extension/` (same folder as this README).
2. Load the unpacked extension in `chrome://extensions`, note its ID.
3. Run `install.bat <extension-id>`.

## Protocol

Chrome native messaging: `uint32` little-endian length prefix + UTF-8 JSON,
frames shaped `{"d": ...}`. The host echoes `d` back; the service worker
console.logs each frame.
