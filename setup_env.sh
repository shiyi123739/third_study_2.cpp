#!/bin/bash
# 激活conda环境
conda activate opencv-env

# 设置库路径
export PKG_CONFIG_PATH=$CONDA_PREFIX/lib/pkgconfig:$PKG_CONFIG_PATH
export LD_LIBRARY_PATH=$CONDA_PREFIX/lib:$LD_LIBRARY_PATH

echo "OpenCV环境已设置"
echo "OpenCV版本: $(pkg-config --modversion opencv4)"
