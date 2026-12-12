import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\includes\js\HENs.js")
s = p.read_text(encoding='utf-8')
old = """function GoldHEN() {
    var version = storage.getString('GHVer', GOLDHEN_DEFAULT);
    var filename = GOLDHEN_VERSIONS[version] || GOLDHEN_VERSIONS[GOLDHEN_DEFAULT];
    storage.session.set('payload_path', HEN_BASE_PATH + filename);
}"""
new = """function GoldHEN() {
    // 14.04: no public GoldHEN release confirmed. Use the 14.04 HEN payload from the
    // 1404test port ("my stuff") when on 14.04. Hardware validation is still pending.
    if (getPs4FwVersion() == 14.04) {
        storage.session.set('payload_path', HEN_BASE_PATH + 'hen1404.bin');
        return;
    }
    var version = storage.getString('GHVer', GOLDHEN_DEFAULT);
    var filename = GOLDHEN_VERSIONS[version] || GOLDHEN_VERSIONS[GOLDHEN_DEFAULT];
    storage.session.set('payload_path', HEN_BASE_PATH + filename);
}"""
if old not in s:
    print('NOT FOUND'); raise SystemExit(1)
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
