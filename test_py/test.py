import sys, os
# If you're importing from build dir, you may need to add the path:
# sys.path.insert(0, os.path.abspath("../build"))  # adjust if needed

import bmf_example
print("2+3 =", bmf_example.add(2,3))
print(bmf_example.greet("Alice"))
