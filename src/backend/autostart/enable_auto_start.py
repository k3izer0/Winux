from pathlib import Path
from pyshortcuts import make_shortcut
import os

print("""
         ██║    ██║██║████╗  ██║██║   ██║╚██╗██╔╝
         ██║ █╗ ██║██║██╔██╗ ██║██║   ██║ ╚███╔╝ ~autostart~
         ██║███╗██║██║██║╚██╗██║██║   ██║ ██╔██╗     
         ╚███╔███╔╝██║██║ ╚████║╚██████╔╝██╔╝ ██╗
          ╚══╝╚══╝ ╚═╝╚═╝  ╚═══╝ ╚═════╝ ╚═╝  ╚═╝""")

name = "winux"

print("[SEARCHING FOR WINUX.EXE...]")
root_directory = Path(__file__).resolve().parent.parent
winux_executable = root_directory /"build" /"winux.exe"

print("[CHECKING IF SHORTCUT ALREADY EXISTS...]")
start_up_folder = Path(os.environ["APPDATA"]) / "Microsoft" / "Windows" / "Start Menu" / "Programs" / "Startup"
winux_short_cut = start_up_folder / "winux.lnk"

if not winux_executable.is_file():
    raise FileNotFoundError(f"winux.exe could not be found \n[Debug info]: {winux_executable}")

if not winux_short_cut.is_file():
    print("[FALSE]")
    print("[CREATING WINUX LINKABLE...]")
    make_shortcut(str(winux_executable), name, folder = "Startup", working_dir=str(winux_executable.parent))
    print("[CREATED SUCCESSFULLY]")

else:
    print("[TRUE]")
    print("shortcut for winux already exists.")

