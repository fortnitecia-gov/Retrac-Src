import pathlib
p = pathlib.Path(r"C:\Users\Nigga12\Downloads\WebKitty-main\WebKitty-main\src\slopkit-afterglow\ps4_offsets.js")
s = p.read_text(encoding='utf-8')
old = """PS4[\"14.02\"] = Object.assign({}, PS4[\"14.00\"], {
});

PS4[\"14.04\"] = Object.assign({}, PS4[\"14.02\"], {
  /*
     14.04 WebKit is treated as the same 14.02/14.00 family for the slopkit entry
     (see 1404test/README_1404_STATUS.md). Kernel offsets below are the 14.04
     values used by the afterglow 14.04 port (dump-verified in that project).
     Hardware validation of the full chain on 14.04 is still pending.
  */
  fw_status:
    \"state=14.04 \" +
    \"afterglow=dump-verified-offsets+static-only \" +
    \"hardware=unverified \" +
    \"anchor=0xe6c30 padding=0xb3a258 swap_rbp=0xa81418\",

  // k1404 kernel offsets (afterglow kernel stage)
  k_anchor: 0x00e6c30,
  k_swap_rbp: 0x0a81418,
  k_prison0: 0x0111fa18,
  k_rootvnode: 0x02136e90,
  k_padding: 0x0b3a258,
  k_ghKmem: 0x0466920,

});"""
new = """PS4[\"14.02\"] = Object.assign({}, PS4[\"14.00\"], {
});

PS4[\"14.04\"] = Object.assign({}, PS4[\"14.02\"], {
  /*
     14.04 WebKit is treated as the same 14.02/14.00 family for the slopkit entry
     (see 1404test/README_1404_STATUS.md). Kernel offsets below are the 14.04
     values used by the afterglow 14.04 port (dump-verified in that project).
     Hardware validation of the full chain on 14.04 is still pending.
  */
  fw_status:
    \"state=14.04 \" +
    \"afterglow=dump-verified-offsets+static-only \" +
    \"hardware=unverified \" +
    \"anchor=0xe6c30 padding=0xb3a258 swap_rbp=0xa81418\",

  // k1404 kernel offsets (afterglow kernel stage)
  k_anchor: 0x00e6c30,
  k_swap_rbp: 0x0a81418,
  k_prison0: 0x0111fa18,
  k_rootvnode: 0x02136e90,
  k_padding: 0x0b3a258,
  k_ghKmem: 0x0466920,
});"""
assert old in s, 'not found'
p.write_text(s.replace(old,new), encoding='utf-8')
print('ok')
