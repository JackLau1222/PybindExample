#include <pybind11/pybind11.h>
#include "common.h"

// Note: we purposely call into _hmp at link time, but in C++ case we just call common too.
// The important thing is _bmf links to _hmp import lib (target _hmp) in CMake.

// include _hmp header behaviour via Python import in runtime if desired.
// But here we provide simple wrappers calling common directly to keep example tiny.

namespace py = pybind11;

PYBIND11_MODULE(_bmf, m) {
    m.doc() = "_bmf module - depends on _hmp and common.dll";
    m.def("bmf_add", [](int a, int b){ return common_add(a,b); }, "add via common");
    m.def("bmf_greet", [](const std::string &name){ return std::string(common_greet(name.c_str())); }, "greet via common");
}
