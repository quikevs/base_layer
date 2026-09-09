@echo off

REM /TC for C
set CompilerLanguage=/TC /std:c11
set CommonCompilerFlags=%CompilerLanguage% /I"../code" /MTd /nologo /fp:fast /Gm- /GR- /EHa- /Od /Oi /WX /W4 /wd4201 /wd4100 /wd4189 /wd4505 /wd4456 /wd4310 /wd4127 /FC /Z7 /D_CRT_SECURE_NO_WARNINGS
set CommonLinkerFlags= -incremental:no

REM TODO - can we just build both with one exe?

IF NOT EXIST build mkdir build
pushd build

REM 64-bit build
del *.pdb > NUL 2> NUL
REM Optimization switches /O2 /Oi /fp:fast
cl %CommonCompilerFlags% ..\code\testbed.cpp -Fmprops.map /link %CommonLinkerFlags%

popd
