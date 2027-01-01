# Bugs and issues

- [x] Performance must be improved
- [x] Proper cleanup of the debugger from Winux
- [x] Failure when encountering monochrome wallpapers (defaults to Google blue)
- [x] Failure when encountering live animated wallpapers (defaults to Google blue)
- [x] JSON rewriter is bad quality
- [x] Hardcoded paths
- [x] INI, TOML & CSS not included
- [x] Kill Winux CLI cmdlet not working



# Possible fixes

I've thought of some possible fixes for the issues that Winux currently has.

To begin with, I'll introduce another component to Winux, called **Monix**. Monix is supposed to act as a monochrome fallback for Matugen. It will scan the wallpaper and check whether it's monochrome or not. If it is, Monix will generate its own monochrome color scheme for Winux.

As for live wallpapers, I've thought about using **FFmpeg** to extract the first frame and generate the color scheme from it.

I also want to find a new solution for supporting multiple file formats, because creating a separate rewriter for every format would be enormous and honestly, pretty stupid.

Lastly, I could implement more JSON configuration options so that users only need to provide the `path_to_config_file`, and my program will modify the specified configuration file instead of relying on hardcoded paths for every application.

The performance part is still something I'm struggling with, because I'm uncertain about how to improve it.