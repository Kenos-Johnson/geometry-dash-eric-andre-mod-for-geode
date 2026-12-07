# Eric Andre Mod (personal Geode mod, iOS)

Makes Geometry Dash run at a chosen aspect ratio (default **3:2**), either
letterboxed with black bars or stretched to fill the screen. 
I vibecoded the FUCK out of this, so it will not be on the official
Geode mod index. Sorry for doing that. You might find it useful, though.

Settings (in Geode's mod settings, restart the game after changing them):

| Setting | Values |
|---|---|
| Enabled | on / off |
| Aspect Ratio | 3:2, 4:3, 16:10, 16:9, 2:1, Custom |
| Custom Width / Height | used only when Aspect Ratio = Custom |
| Fit Mode | Letterbox (black bars) / Stretch |

## Before building: match versions

In `mod.json`, check these against what your phone shows in Geode:

- `"geode"`: your Geode loader version (currently `6.1.0`). If your phone
  runs an older 6.x version, lower this to match.
- `"gd"` → `"ios"`: your Geometry Dash version (currently `2.2091`).

## Building

iOS builds need macOS + Xcode, so the simplest route from Linux is GitHub
Actions (it uses a free macOS runner):

1. Eric Andre.
2. The **Build Geode Mod (iOS)** workflow runs on every push (or start it by
   hand from the Actions tab).
3. When it finishes, download the **Build Output** artifact from the run page
   and unzip it. Inside is `local.custom-aspect-ratio.geode`.

And macOS actions minutes count 10×.

If you have a Mac: install the Geode CLI and SDK, run
`geode sdk install-binaries --platform ios`, then `geode build -p ios`.

## Installing on the phone

Use whichever method your Geode launcher supports:

- Launcher web server: in the Geode iOS launcher, hold "iOS Launcher" in
  Settings → About for 3 seconds to unlock Developer Mode, turn on Web Server,
  then open `http://<phone-ip>:8080` on your computer and upload the `.geode`.
  This also shows logs.
- Or copy the `.geode` file into Geode's `mods` folder with the Files app.

## If something looks wrong

Put it in your microwave and make it **real hot** like a **soup** or a **dip**. We call it *Heat&nbsp;'n'&nbsp;Sip*.

- Very tasty and healthy too.
- Granny Cream's Hot Butter Ice Cream.
