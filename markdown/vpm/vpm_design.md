### Speech Engine Design

> Android 音箱产品的语音交互包括录音，前端算法，就近唤醒，大脑交互，技能分发等模块．整体架构为c-s结构，采用binder IPC. 其中录音，前端算法，就近唤醒集成到server端MiVpmService，大脑交互和技能分发作为client端集成到MicoLauncher.
![..](/assets/images/SpeechEngine.png)
![..](http://v9.git.n.xiaomi.com/xulongqiu/doc/raw/master/markdown/assets/images/SpeechEngine.png)


> Server端设计

* VpmServer持有VpmWrapper, MdSpeechWrapper, WorkThread, DataProvider. 
* VpmWrapper返回的数据缓存到队列，应用层通过VpmClient::read()来读取处理后的数据．
* VpmWrapper封装算法库libvpm.so的接口
* MdSpeechWrapper封装分布式唤醒/数据打包库libmdspeech.so的接口
* WorkThread主要逻辑工作线程，持有一个事件队列，异步处理VpmWrapper/MdSpeechWrapper通知上来的消息,通过binder IPC 通知到所有client端，回调java层的listener, 将最终唤醒相关的事件通知到应用层．
* DataProvider实现数据来源的封装，数据来源可以是AudioRecord和wav文件. 通过* DataProvider::(sp<VrManager> vm, bool from_file, const char* file_path)来创建数据来源．

> 响应延时统计

&ensp;&ensp;&ensp;系统设计了唤醒延时和query响应延时自动统计。其实现为整个audio 处理链路增加帧相对时间戳，整个系统为事件驱动型。
* 如果支持响应延时自动统计，算法sdk必须实现时间戳接口．
* 唤醒延时: 算法延时 + 事件传输延时 + 应答音延时
  * 算法延时: 唤醒事件的时间点 - 唤醒音频最后一帧的时间点
  * 事件传输延时: 执行播放时间点 - 唤醒事件的时间点
  * 播放延时: Android系统的播放延时，相对固定，LX04约为100ms
* TTS响应延时: TtsPlayer start 时间点 - asr audio 最后一帧时间点
* 查看: 以日志的形式存储在mico.log，　可以logcat -v time|grep MICO.latency来过滤．

> 调试

* 录音数据获取
  * 通过AudioRecord录取的原始录音和通过算法处理后的唤醒数据和asr数据是不会保存文件的
  * 如果需要保存录音文件，执行命令以下命令: 
   ``` 
    mkdir -p /sdcard/vpm/wav 
    touch /sdcard/vpm/vpm.debug 
   ```
  * 录音文件会存放在/sdcard/vpm/wav/文件夹下，原始录音数据命名类似: VpmService_record_xx.wav, 每个文件固定30M音频数据, 保存最近的三个文件; 处理后的单路音频: VpmService_processed_xx.wav，每个文件大小不固定，最大10M，循环保存三个文件；保存最近的50次唤醒数据；asr 音频VpmService_asr_xx.wav，最多循环保存50个音频文件。

* 查看log

  * 查看该模块的所有log: logcat -v time|grep Vpm
  * 如果需要详细log: #define LOG_DETAIL 1　＠include/IEventListener.h
  * log文件会保存在/sdcard/vpm/log/vpmservice.log, 文件最大5M, 满5M后重命名为vpmservice.log.bak



