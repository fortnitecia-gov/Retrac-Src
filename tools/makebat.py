import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\host.bat")
p.write_text("@echo off\r\ncd /d \"%~dp0\"\r\npython host.py %*\r\npause\r\n", encoding="utf-8")
print("ok")
