### 使用说明
* jni 目录下的文件是给算法对接方的一个demo, 集成到项目参考文档[doc/vpm_for_dev.pdf].
* 设置android_ndk路径到PATH目录
* 执行ndk_build将会编译整个jni项目，文件生成在libs文件件下．
* 算法输出要求
  * vpm_sdk_厂商_版本＿日期.tar.gz 或者　vpm_sdk_厂商_版本＿日期.zip ，　如vpm_sdk_horizon_1_6_6_20191001.tar.gz
  * 输出目录结构
  ```
    ├── config/
    ├── libvpm.so
    ├── vpm_sdk.h
    └── vpm_sdk_厂商_版本＿日期_测试报告.pdf
  ```
  * libvpm.so, 实现基本功能后还需要实现vpm_get_version_info(),　版本号是必现的．
  * 配置文件(如有)， 放在一个文件夹内，不要给几个单独的文件,　接口设置配置文件路径只设置到配置文件最外层路径. 比如cfg_file_path="/vendor/etc/vpm/config/"
  * 需要同时输出自测报告  