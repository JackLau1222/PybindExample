import os, sys
print("sys.path[0..3]=", sys.path[:4])
import _bmf
print("bmf_add:", _bmf.bmf_add(2,3))
print("bmf_greet:", _bmf.bmf_greet("Alice"))

# also test _hmp directly
import _hmp
print("hmp_add:", _hmp.hmp_add(5,6))
print("hmp_greet:", _hmp.hmp_greet("Bob"))
