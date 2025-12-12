import sys
import subprocess
import importlib.util

def is_module_installed(module_name):
    return importlib.util.find_spec(module_name) is not None

try:
    if not is_module_installed("intelhex"):
        print("intelhex not found. Installing into current Python environment...")
        subprocess.check_call([sys.executable, "-m", "pip", "install", "--upgrade", "intelhex"])
        print("intelhex installed successfully.")
    else:
        print("intelhex is already installed.")
except Exception as e:
    print(f"Error handling intelhex: {str(e)}")
    sys.exit(1)
