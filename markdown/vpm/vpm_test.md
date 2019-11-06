### Android音箱算法声学测试

这个文档是给到声学实验测试使用的．

> 设备使用
* 对于稳定版是不支持打开adb的，需要刷机到daily版本，刷机工具找相关开发获取．
* 同时按下电源键和音量+键，调出Android原生设置，打开adb调试;
* mini usb 作为供电和adb口, 最好使用usb3.0的口进行供电
* wifi联网, launcher 首次启动自动进入配网界面; 二次配网下滑屏幕从设置进入
* 具体型号不同，上电方式可能会有不同

> LOG

* 进入测试模式，只有asr识别，没有nlp执行功能．
```
setprop persist.mi.lab.test 1
```
* log过滤，这个文件会存储唤醒日志和asr日志
```
/sdcard/vpm/log/vpmclient.log
```
* 版本号，报告中最好能体现算法版本号和ROM版本号
```
cat cat /vendor/etc/mdspeech/mdspeech.conf |grep version   #就近唤醒版本
cat /sdcard/vpm/vpm_version.log　　　　　　　　　　　　　　　　 #前端算法版本
getprop |grep ro.mi.sw　　　　　　　　　　　　　　　　　　　　　　#ROM版本号和channel
```

> 音乐播放

* 单独播放，唤醒不会影响播放的音量
```
adb push 音频文件 /sdcard/vpm/
MiPlayerDemo /sdcard/vpm/音频文件 # 空格键暂停/继续
```
* 通过MiVpmClient运行时命令播放，自动循环播放，唤醒后音量自动降低　**已经不再支持**
```
adb push 音频文件 /sdcard/vpm/
playmusic,/sdcard/vpm/音频文件 #MiVpmClient 运行时命令
```

> 调节音量(0 - 15)

```
am broadcast -a android.media.VOLUME_CHANGED_ACTION --ei android.media.EXTRA_VOLUME_STREAM_TYPE 3 --ei android.media.EXTRA_VOLUME_STREAM_VALUE 0
```
以上命令在没有播放的时候指令才能生效；　也可以通过音量键调节．

> [更多问题解决方式](https://wiki.n.miui.com/pages/viewpage.action?pageId=126759554)