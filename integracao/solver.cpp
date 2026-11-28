#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

double soma(double a, double b){
    return a + b;
}

double multiplica(double c, double d){
    return c * d;
}

PYBIND11_MODULE(meu_solver, m){
    m.doc() = "teste integração cpp e python";

    m.def("soma", &soma);

    m.def("multiplica", &multiplica);
}