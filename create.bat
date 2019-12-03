if not exist Build ( mkdir Build )
pushd Build
del /F /Q /S *
if $%1$ == $$ (
cmake .. -G "Visual Studio 15 2017"
) else (
cmake .. -G "Visual Studio 15 2017 %1"
)
popd
