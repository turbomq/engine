from setuptools import setup
from Cython.Build import cythonize
from setuptools import Extension
import platform
import os

sources = ['src/turbomq.pyx',
           'src/fifo.c',
           'src/engine.c',
           'src/queue.c',
           'src/linked_list.c',
           'src/utils.c',
           'src/hashmap.c',
           'src/in_stream.c',
           'src/out_stream.c',
           'src/message.c',
           'src/array_list.c',
           'src/command.c']

system = platform.system()

if system == 'Linux':
    sources.append('src/ioloop_linux.c')
elif os.name == 'posix':
    sources.append('src/ioloop_posix.c')
else:
    print('Unsupported OS :(')

extensions = [
    Extension('turbomq',
              sources,
              include_dirs=['./include'])
]

setup(
    ext_modules=cythonize(extensions, compiler_directives={'language_level': '3'}),
    include_package_data=True,
    zip_safe=False
)
