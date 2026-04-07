set -e

bin_name=my_cms_lab
workspace=../../..
ARCH=$(uname -m | sed 's/x86_64/x86_64/' | sed 's/aarch64/arm/')
lib_path=${workspace}/compiler/include
compiler_path=${workspace}/compiler/${ARCH}
testbin_path=${workspace}/npc_test/app_bin/${bin_name}

if [ ! -d "../defaultGroup/bin/" ]; then
    mkdir ../defaultGroup/bin/ | true;
fi
if [ ! -d "../defaultGroup/lib/" ]; then
    mkdir ../defaultGroup/lib/ | true;
fi
cp ${lib_path}/* ../defaultGroup/lib/ -rf
cp ${compiler_path}/* ./ -rf

chmod 777 * -R
export LD_LIBRARY_PATH=./
./icomp -file icompCommandjson.txt | tee compiler_log_${bin_name}.log 2>&1
./ilink ../defaultGroup/bin/${bin_name}.obj

if [ ! -d "${testbin_path}/" ]; then
    mkdir "${testbin_path}/" | true;
fi
cp ../defaultGroup/bin/* ${testbin_path}/  -rf
cp ../defaultGroup/types_constant.h ${testbin_path}/  -rf
