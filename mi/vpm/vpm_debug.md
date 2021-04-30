#
## Voice Preprocess Module 调试说明文档V0.2

> 设备使用

* mini usb 作为供电和adb口
* wifi联网
* 重新挂在/system /vendor 分区
```
adb root
adb disable-verity
adb reboot
adb root
adb remount
```
* 切换到root用户
```
su
```

> 前端算法需要实现的功能

* 需要实现的基本接口
```
start|stop|wakeup|unwakeup|disvad|envad|diswuw|enwuw|pause|resume|asrtimeout,ms|envoip|disvoip
```
* 唤醒调优
* ASR调优　**以下日志获取方式不再支持**
logcat -v time\|grep -E 'eventHandler\|RESULT\_ASR\|NLP\_SPEAK'
```
08-22 18:53:10.163 V/VrManager::main( 2641): eventHandler: msg(0)=VRMANAGER_MSG_WAKEUP
08-22 18:53:10.211 V/VrManager::main( 2641): eventHandler: msg(2)=VRMANAGER_MSG_ASR_START
08-22 18:53:11.270 V/VrManager::main( 2641): RESULT_ASR:
08-22 18:53:12.541 V/VrManager::main( 2641): RESULT_ASR: 大点
08-22 18:53:12.669 V/VrManager::main( 2641): RESULT_ASR: 明天
08-22 18:53:12.761 V/VrManager::main( 2641): RESULT_ASR: 明天的天
08-22 18:53:13.008 V/VrManager::main( 2641): RESULT_ASR: 明天的天气
08-22 18:53:13.019 V/VrManager::main( 2641): eventHandler: msg(3)=VRMANAGER_MSG_ASR_END
08-22 18:53:13.842 V/VrManager::main( 2641): RESULT_ASR: 明天的天气
08-22 18:53:14.186 V/VrManager::main( 2641): NLP_SPEAK: 明天多云，21度到31度，无风，空气质量优。
```

> 前端算法调试(MiVpmService)

* 更新libvpm.so
```
adb push libvpm.so /system/lib
```
* 更新配置文件
```
adb push vpm_config/ /vendor/etc/vpm_config
```
* 设置配置文件路径

```
setprop persist.mi.vpm.cfgfile /vendor/etc/vpm_config/
```

* 重启生效

```
killall MiVpmService # 自动重启server,使用最新推进去的库和配置文件
```

> MiVpmClient

对于没有安装launcher的版本, 提供了这个demo来测试.

> 调试: log和保存文件

* 打开保存文件功能
```
touch /sdcard/vpm/vpm.debug
```
* 原始录音文件
```
/sdcard/vpm/wav/Vpmservice_record_0.wav
完整的可播放的文件大小为6M, 最多存储8个, 不到6M的文件为缺少wav头的wav文件, wav文件头为44个字节.
```
* 唤醒后的asr文件
```
/sdcard/vpm/wav/Vpmservice_asr_0.wav
最多存储50个文件.
```
* 算法处理后的单路音频
```
/sdcard/vpm/wav/Vpmservice_processed_0.wav
完整的可播放的文件大小为6M, 最多存储8个.
```
* 实时查看主程序log
```
logcat -v time|grep Vpm
```
* 通过log\_callback\(\) 打印的log

lvl &gt; VPM\_LOG\_LVL\_DEBUG的log将不被打印; `const char* tag`作为TAG传递给Android log系统.

* 主程序的log会保存到文件/sdcard/vpm/log/vpmservice.log

> 其他工具

* 参考信号选择: 重新启动MiVpmDemo生效，仅LX04支持
```
setprop config.mi.audio.aec.loopback 1 选择cpu内部loopback
setprop config.mi.audio.aec.loopback 0 选择外部adc采集参考信号
```
* 单独录音指令
```
audiorecord.sh /sdcard/xxx/xxx/record.wav　使用ctrl+c退出
```
* 单独播放指令
```
MiPlayerDemo /sdcard/xxx/xxx/playfile.xx 空格键pause/play, q键退出
```
* 边播边录指令:
```
audioloop.sh /sdcard/xxx/playfile.xx /sdcard/xxx/record.wav [t] 使用ctrl+c退出, t为时长,可选参数, 单位秒, 默认为10s
```
* 查看当前CPU核心数和运行频率
```
checkcpu.sh
```
* 关闭温控, 强制四核心 x 1.5G运行
```
setCpuEnv.sh 1500000 1500000 performance
persist.mi.mdspeech.cfgfile
```

> MdSpeech调试

* 默认appid和token
```
appid=2882303761517406049
token=5681740678049
```
* 设置配置文件路径
```
setprop persist.mi.mdspeech.cfgfile /sdcard/vpm/mdspeech/mdspeech.conf
默认为: /vendor/etc/mdspeech/mdspeech.conf
注意/vendor 目录下的所有文件都是只读的,程序中不要试图写数据
```
* 查看device id
```
getprop ro.mi.device.id
```
* 更新mdspeech.so 和依赖库
```
adb push mdspeech.so /system/lib/
注意: 依赖库也要push到/system/lib/下面, 且库的名字不要改
```
* 更新配置文件
```
adb push mdspeech/mdspeech.conf /vendor/etc/mdspeech/mdspeech.conf
注意: push到路径需要和通过persist.mi.mdspeech.cfgfile 配置的路径一致
```
* 重启生效
```
killall MiVpmService
```

> 可能出现的问题

* 无法唤醒
  * 集成阶段: 
    * 一般是由于初始化出错导致的
    * ps -A|grep MiV 来查看进程是否起来, 如果没有起来, 通过logcat -v time 来查看crash日志;
    * 如果已经起来了, 通过logcat -v time|grep Vpm, 同时killall MiVpmService 重启service,查看初始化的时候是否出错.

  * 测试同学发现问题:
    * 先检测是否有MiVpmService进程，然后top -H　查看看各个线程cpu占用是否正常，如果占用非常低，基本是vpmservice没有start, start动作是MicoLauncher:SpeechManager.java 触发的;
    * ```logcat -v time|grep Vpm```然后唤醒，查看是否有日志输出,　如果没有，grep mClients /sdcard/vpm/log/vpmservice.log看看当前client是否为0,当client为０的时候会stop VpmService.
    * 如果mClients不为0, touch /sdcard/vpm/vpm.debug，打开音频文件保存功能，查看保存的录音是否正常，接下来谁的问题谁分析;
    * 如果vpm有日志输出，logcat -v time|grep MICO.speech 查看MicoLauncher是否收到了事件
    * MicoLauncher收到事件后会放到一个Handler里，如果Handler处理的任务有阻塞，会因为事件得不到响应，从而导致唤醒不了．
* 很大声音才能唤醒
  * 要考虑是aec回声消除不干净造成，这种问题先确保录音原始相位是正确的，即参考信号要超前于mic信号，一般超前2-5ms, 如果出现了参考信号滞后于麦克信号，audiohal出来问题;
  * 如果参考信号和mic信号相位正确, 找算法解决．
