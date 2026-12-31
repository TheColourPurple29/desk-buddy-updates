"""Turn the web pages into the compressed copies inside Buddy. Only needed if you change a page."""
import gzip, os
here = os.path.dirname(os.path.abspath(__file__))
for page, header, name in (("phone.html", "phone_page.h", "PHONE_PAGE"), ("eye_lab.html", "eyelab_page.h", "EYELAB_PAGE"), ("memos.html", "memo_page.h", "MEMO_PAGE")):
    z = gzip.compress(open(os.path.join(here, page), "rb").read(), 9, mtime=0)
    with open(os.path.join(here, "..", "Desk_Buddy_C3", header), "w", encoding="utf-8") as f:
        f.write("// %s, compressed. Made from the page in the Web_page_source folder - edit that, not this.\n" % page)
        f.write("#pragma once\n#include <pgmspace.h>\nstatic const uint8_t %s[] PROGMEM = {\n" % name)
        for i in range(0, len(z), 32):
            f.write("  " + ",".join(map(str, z[i:i + 32])) + ",\n")
        f.write("};\n")
    print("Packed %s: %d bytes" % (page, len(z)))
