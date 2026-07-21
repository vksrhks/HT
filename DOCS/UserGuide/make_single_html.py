import os
import base64
import re

html_path = r"C:\PROJECT\DFG\HT\HTv3.4\DOCS\UserGuide\index.html"
out_path = r"C:\PROJECT\DFG\HT\HTv3.4\DOCS\HT_Config_UserGuide.html"
base_dir = r"C:\PROJECT\DFG\HT\HTv3.4\DOCS\UserGuide"

print(f"Reading {html_path}...")
with open(html_path, "r", encoding="utf-8") as f:
    content = f.read()

def replacer(match):
    img_rel_path = match.group(1)
    img_full_path = os.path.join(base_dir, img_rel_path.replace("/", "\\"))
    
    if os.path.exists(img_full_path):
        with open(img_full_path, "rb") as img_file:
            encoded_string = base64.b64encode(img_file.read()).decode('utf-8')
        print(f"Embedded {img_rel_path}")
        return f'src="data:image/png;base64,{encoded_string}"'
    else:
        print(f"Warning: Image not found {img_full_path}")
        return match.group(0)

pattern = re.compile(r'src="(images/[^"]+\.png)"')
new_content = pattern.sub(replacer, content)

with open(out_path, "w", encoding="utf-8") as f:
    f.write(new_content)

print(f"\nSuccess! Single file manual created at:\n{out_path}")
