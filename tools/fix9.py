import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\README.md")
s = p.read_text(encoding='utf-8')
s = s.replace("| **Wobkot (Slopkit)**      | Afterglow |   9.00 - 14.02 |",
              "| **Wobkot (Slopkit)**      | Afterglow |   9.00 - 14.02 |")
s = s.replace("| **Slopkit**     | Afterglow  |  14.00 - 14.02 |",
              "| **Slopkit**     | Afterglow  |  14.00 - 14.04 (14.04 experimental) |")
p.write_text(s, encoding='utf-8')
print('ok')
