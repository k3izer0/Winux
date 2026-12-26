from pathlib import Path
from pyshortcuts import make_shortcut
import os

print("""
         ██║    ██║██║████╗  ██║██║   ██║╚██╗██╔╝
         ██║ █╗ ██║██║██╔██╗ ██║██║   ██║ ╚███╔╝ ~disable autostart~
         ██║███╗██║██║██║╚██╗██║██║   ██║ ██╔██╗     
         ╚███╔███╔╝██║██║ ╚████║╚██████╔╝██╔╝ ██╗
          ╚══╝╚══╝ ╚═╝╚═╝  ╚═══╝ ╚═════╝ ╚═╝  ╚═╝""")


start_up_folder = Path(os.environ["APPDATA"]) / "Microsoft" / "Windows" / "Start Menu" / "Programs" / "Startup"
winux_short_cut = start_up_folder / "winux.lnk"

if winux_short_cut.is_file():
    winux_short_cut.unlink()
    print("Shortcut deleted!")
   
else:
    print("No Winux shortcut found.")
