"""Launch argv_check.exe the way Ray launches raylet.exe, with a non-ASCII argument."""
import subprocess
import sys

arg = "C:\\to\u03a9\\python.exe"
expected = arg.encode("utf-8").hex().upper()
result = subprocess.run([sys.argv[1], arg, expected])
sys.exit(result.returncode)
