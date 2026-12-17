"""Copy argv_probe.exe into an ASCII and a non-ASCII folder, then launch it
from Python the same way Ray launches raylet.exe (subprocess -> CreateProcessW)."""
import os
import shutil
import subprocess
import sys

probe = os.path.abspath(sys.argv[1])

# Control name must NOT be what Windows best-fit maps the non-ASCII name to
# (cp1252 maps U+03A9 to "O", so "toO" would make the test pass by accident).
for name in ["ctrl", "to\u03a9"]:
    folder = os.path.join("C:\\", name)
    os.makedirs(folder, exist_ok=True)
    target = os.path.join(folder, "probe.exe")
    shutil.copy(probe, target)
    # ascii() so printing never depends on the console code page.
    print(f"=== target = {ascii(target)}  (\\u03a9 = U+03A9, UTF-8 bytes CE A9)", flush=True)
    subprocess.run([target, target], check=True)
