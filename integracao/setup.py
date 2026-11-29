from setuptools import setup
from pybind11.setup_helpers import Pybind11Extension, build_ext

ext_modules = [
    Pybind11Extension(
        "meu_solver",
        ["solver.cpp", "similaridade.cpp", "recomendacao.cpp", "esparsa.cpp"],
        cxx_std=17
    )
]

setup(
    name="meu_solver",
    version="0.1",
    description="A C++ extension module for solving problems",
    ext_modules=ext_modules,
    cmdclass={"build_ext": build_ext},
    zip_safe=False
)
