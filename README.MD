### 仓库说明
本项目构建基于Segment Anything Model的一键部署服务，使用gRPC协议接收图像和发出图像
cmake -DgRPC_INSTALL=ON -DgRPC_BUILD_TESTS=OFF -DCMAKE_INSTALL_PREFIX=$MY_INSTALL_DIR ..