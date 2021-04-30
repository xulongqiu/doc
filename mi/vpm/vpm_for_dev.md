### vpm 集成文档
> 工程路径
```
vendor/mi/frameworks/av/vpm/
```
> 代码结构
```
.
├── config
│   ├── mi_lx04
│   │   ├── current   #daily版本从这个目录拷贝配置文件，算法/就近唤醒SDK刚刚发布的版本未测试通过之前，先放在这个目录．
│   │   │   ├── hrsc　#地平线
│   │   │   ├── mdspeech　#就近唤醒
│   │   │   └── sai_config　#声智
│   │   └── stable　　#dev和fac版本从这个目录拷贝配置文件，算法/就近唤醒SDK测试通过后提交到这个目录
│   │       ├── hrsc
│   │       ├── mdspeech
│   │       └── sai_config
│   └── mi_x08a
│       ├── current　#暂时没有区分current还是stable,总是使用current
│       │   ├── hrsc
│       │   └── mdspeech
│       └── stable
│           ├── hrsc
│           └── mdspeech
├── data
│   └── sound　#用户调试或者是测试的音频文件
├── doc　　　　 #文档
├── include　　#头文件
│   └── mibrain
│       └── mi_oauth
├── libs
│   ├── lib
│   │   ├── mi_lx04
│   │   │   ├── current #daily版本从这个目录拷贝库文件
│   │   │   └── stable  #dev和fac版本从这个目录拷贝库文件
│   │   └── mi_x08a　　　
│   │       ├── current #暂时没有区分current还是stable,总是使用current
│   │       └── stable
│   ├── libmdspeech  #就近唤醒接口(mdspeech.h)的空实现文件，调试用的
│   └── libvpm　　　　#前端算法(vpm_sdk.h)接口的的空实现文件，调式用的
├── src　　　　　　# 源码目录
│   └── cJSON
│       └── tests
└── test
    └── Hw_test　#硬件测试的一些文件

```
* 如果同一个项目有多家算法提供商，具体参考文件目录，举一反三．
* 使用本git仓库projs/vpm_sdk/doc/libvpm_lx04.sh更新前端算法库和配置文件
* 使用本git仓库projs/vpm_sdk/doc/libmdspeech_lx04.sh更新就近唤醒算法库和配置文件

> 代码格式化:
* 基本命名规则: 类名称为首字符大写驼峰命名，类函数名为首字符小写的驼峰命名，类成员变量m开头的驼峰命名, c函数全小写加下划线命名，临时变量全小写加下划线命名．
* 格式化: 使用astyle格式化代码．
  * 如果使用vim,建议将本git仓库下projs/vpm_sdk/doc/.vimastyle文件添加到.vimrc文件, shitf + f格式化代码;
  * 如果使用其他编辑器，建议安装astyle插件，格式化设置参考.vimastyle文件内容

> 生成目标
* bin文件: MiVpmService, MiVpmClient
* so文件: libmivpmclient.so　

> 调试
* 代码目录下有push.sh，编译完成后，如果改动了client端的代码，执行./push.sh app来更新MicoLauncher代码libmivpmclient.so, 重新编译安装MicoLauncher.
* 执行push.sh 更新MiVpmService

> 代码提交
* 编译通过
* 简单自测通过:cpu,memory占用，唤醒，识别，新增feature仔细自测．
* 更新doc/update.txt，详细记录本地提交更新的内容，如果是修改的bug,需要列出bug问题描述


