#include <pybind11/pybind11.h>
#include "common.h"

namespace py = pybind11;

PYBIND11_MODULE(_hmp, m) {
    m.doc() = "_hmp module - thin wrapper around common.dll";
    m.def("hmp_add", [](int a, int b){ return common_add(a,b); }, "add via common");
    m.def("hmp_greet", [](const std::string &name){ return std::string(common_greet(name.c_str())); }, "greet via common");
}
