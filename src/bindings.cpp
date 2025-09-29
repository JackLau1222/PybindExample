#include <pybind11/pybind11.h>
#include "lib.h"

namespace py = pybind11;

PYBIND11_MODULE(bmf_example, m) {
    m.doc() = "tiny example module built with pybind11";
    m.def("add", &add, "Add two integers");
    m.def("greet", &greet, "Greet somebody");
}
