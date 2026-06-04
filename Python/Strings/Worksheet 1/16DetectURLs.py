# 16. Detect URLs Within a String

# Input:
# "Check this link: https://openai.com and http://github.com"

# Expected Output:
# ['https://openai.com', 'http://github.com']

import re

text = "Check this link: https://openai.com and http://github.com"

urls = re.findall(r'https?://\S+', text)

print("URLs found:", urls)