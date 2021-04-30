### vpm 集成文档

> 目录结构
```
.
├── ssh        #ssh key
│   └── lx05_public_key
├── toolchain-sunxi-musl-lx05.tar.gz   #toolchain
├── usr        #用到的一些库和头文件
│   ├── include
│   └── lib
└── vpm        #算法sdk头文件
    └── xiaoai_sdk.h
```

> 调试
* 连接
  * 配网: 使用小爱音箱app完成设置配网
  * 连接: 对于没有开发usb接口的设备, 使用ssh, ssh key为ssh/lx05_public_key
* 算法
  * 算法实现vpm/xiaoai_sdk.h 中的接口, 编译成一个共享库 libvpm.so, libvpm.so需要实现录音功能, 声卡为/dev/snd/pcmC0D0c
  * 将 libvpm.so scp 到设备的/tmp/目录或者/data/目录, mount --bind /tmp/libvpm.so /usr/lib/libvpm.so 挂载到/usr/lib/libvpm.so
  * 算法用的所有配置文件放在同一个文件夹, 比如horizon, 将horizon文件夹scp到/tmp/目录或者/data/目录, mount --bind /tmp/horizon /usr/share/horizon 挂载到/usr/share/horizon目录
* 启动语音交互线程pns, pns进程链接了libvpm.so库
  * /etc/init.d/pns stop, 然后手动在前台启动pns进程: mipns-horizon -c /tmp/config/path/ -r opus32 -l
  * 也可以/etc/init.d/pns start启动pns进程, 默认参数为 -c /usr/share/horizon/ -r opus32 -l

> 硬件
* 录音 arecord -D hw:0,0 -c 3 -r 16000 -f S16_LE -t wav record.wav
* 放音 aplay *.wav