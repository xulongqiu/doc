### Voice Preprocess Module 说明文档 V1.6

> 编译

* #### Android

  前端算法模块提供native层的动态库，使用NDK进行编译, 建议使用[ndk_r17b](https://developer.android.com/ndk/downloads/)版本， platform &gt;= anddroid-26.
* #### 其他系统
  编译工具链单独提供, 输出文件格式单独要求.

> 版本

| 版本 | 说明 | 发布时间 |备注|
| :--- | :--- | :--- | :--- |
|1.0|初始版本|2018-06-14|xulongqiu@xiaomi.com|
|1.1|修改vpm_audio_config_t|2018-06-15|xulongqiu@xiaomi.com|
|1.2|增加接口vpm_get_verison_info()获取版本信息 <br> 增加回调processed_data_callback()用于回传处理后的单路数据|2018-07-13|xulongqiu@xiaomi.com|
|1.3|增加VPM_PARAS_TYPE_VOIP_DATA_SWITCH|2018-10-22|xulongqiu@xiaomi.com|
|1.4|增加VPM_EVENT_WAKEUP_SUSPECT支持疑似唤醒; 增加VPM_PARAS_TYPE_ASR_LENGTH支持asr辅助判停|2019-01-24|xulongqiu@xiaomi.com|
|1.5|增加VPM_EVENT_LOCAL_CMD_WORD支持本地热词检测|2020-07-09|xulongqiu@xiaomi.com|
|1.6|增加VPM_PARAS_TYPE_SLEEP_MODE_SWITCH支持低功耗模式|2020-07-24|xulongqiu@xiaomi.com|

> 协议

**工作模式**
在init的时候通过config-&gt;effect_mode进行配置，Android版本需要支持ASR模式和VOIP模式; 其他项目咨询对应接口人确定支持的模式.

| vpm_effect_mode_t | 说明 |
| :--- | :--- |
| VPM_EFFECT_MODE_NONE | 不需要音效处理，只需要根据输入输出配置决定是否需要进行多通道mix和resample |
| VPM_EFFECT_MODE_ASR | 语音识别模式 |
| VPM_EFFECT_MODE_VOIP | 语音通话模式|

**事件通知**
通过回调函数event_callback(void* cookie, vpm_event_t event)来通知业务层

| vpm_event_t | 说明 |
| :--- | :--- |
| VPM_EVENT_WAKE_NORMAL | 唤醒后再下发命令，如: "小爱同学" -唤醒-&gt; "今天天气怎么样" |
| VPM_EVENT_WAKE_ONESHOT | 唤醒词命令一起下发，如: "小爱同学，今天天气怎么样" |
| VPM_EVENT_WAIT_ASR_TIMEOUT | 唤醒后Ｔ时间内没有检测到声音，发送该事件，同时算法模块进入未唤醒状态; 其中Ｔ通过VPM_PARAS_TYPE_WAIT_ASR_TIMEOUT设置 |
| VPM_EVENT_VAD_BEGIN | 唤醒后只要检测到ASR数据，发送该事件 |
| VPM_EVENT_VAD_MID | 暂未使用 |
| VPM_EVENT_VAD_END | ASR数据结束 |
|VPM_EVENT_WAKE_SUSPECT|疑似唤醒|
|VPM_EVENT_LOCAL_CMD_WORD|本地热词检测通知, 参考vpm_local_word_t和event_callback|
|VPM_EVENT_PRE_WAKEUP|低功耗模式下一级唤醒模型检测到唤醒, 暂时未用到|

**参数设置**
通过vpm_set_paras(const vpm_paras_t* para)来动态设置工作参数，参数为key-value的形式

| vpm_event_t | 说明 | value type |
| :--- | :--- | :--- |
| VPM_PARAS_TYPE_EFFECT_MODE | 运行时工作模式，比如由语音识别模式切换到voip模式;暂时未用到 | vpm_effect_mode_t |
| VPM_PARAS_TYPE_WAIT_ASR_<br>TIMEOUT | 设置等待ASR的超时时间，比如设置为2s，则唤醒后2秒内没有检测到用户命令，发送VPM_EVENT_WAIT_ASR_TIMEOUT事件通知业务层 | unsigned int, ms |
| VPM_PARAS_TYPE_VAD_TIMEOUT | 设置vad检测超时时间，比如设置为0.3秒，如果连续0.3秒内没有语音输入，则认为命令输入结束; 特别说明一点，这个值应该是算法给出的一个经验值; | unsigned int, ms |
| VPM_PARAS_TYPE_WAKEUP_DATA_<br>SWITCH | 这个设置为0后，只需要调用回调event_callback通知唤醒事件，不需要调用回调wakeup_data_callback回传唤醒数据。 | unsigned int |
| VPM_PARAS_TYPE_VAD_SWITCH | 暂时未用到 | unsigned int |
| VPM_PARAS_TYPE_PROCESSED_<br>DATA_SWITCH | 暂时不支持运行时动态设置| unsigned int |
|VPM_PARAS_TYPE_VOIP_<br>DATA_SWITCH|是否需要回传voip的数据，设置为0后，不需要回传,算法关闭voip处理相关的模块|unsigned int|
|VPM_PARAS_TYPE_ONESHOT_SWITCH|是否支持Oneshot模式, 0为关闭oneshot模式|unsigned int|
|VPM_PARAS_TYPE_ASR_LENGTH|语音识别结果通知, 用于asr辅助vad判停|unsigned int|
|VPM_PARAS_TYPE_WAKEUP_SENSIBILITY|唤醒灵敏度设置|float[0.0f-1.0f]|
|VPM_PARAS_TYPE_VOICE_WAKEUP_SWITCH|唤醒抑制,设置为0后,不再进行唤醒词检测,用于声纹注册场景|unsigned int|
|VPM_PARAS_TYPE_DIALOG_MODE_SWITCH|全双工连续对话模式|unsigned int|
|VPM_PARAS_TYPE_SLEEP_MODE_SWITCH|低功耗模式,1进入低功耗模式|unsigned int|
||||


**工作状态**
通过vpm_set_status(vpm_status_t st)来设置算法模块工作状态

| vpm_status_t | 说明 |
| :--- | :--- |
| VPM_STATUS_WAKEUP | 设置算法模块为唤醒状态，按键唤醒、调试、多轮会话时使用, 处理逻辑跟语音唤醒一致 |
| VPM_STATUS_UNWAKEUP | 设置算法为未唤醒状态，调试，多轮会话使用,进入idle状态 |
| VPM_STATUS_ASR_PAUSE | 在未开启算法VAD且唤醒后，用于控制算法模块停止回传asr数据, 暂未用到 |
| VPM_STATUS_ASR_RESUME | 在未开启算法VAD且唤醒后，用于控制算法模块继续回传asr数据, 暂未用到 |

**回传数据分包类型**
asr数据长度不定，就有了分包回传数据的需要

| vpm_callback_data_type_t |  |
| :--- | :--- |
| VPM_CALLBACK_DATA_ALL | 一次回传包含全部数据，例如wakeup audio data|
| VPM_CALLBACK_DATA_HEADER | 需要分包回传数据的第一包，必须设置vpm_callback_data_t::buffer::start_time |
| VPM_CALLBACK_DATA_MIDDLE | 分包回传数据的中间包，可以不设置vpm_callback_data_t::buffer::start_time, 即 vpm_callback_data_t::buffer::start_time = 0 |
| VPM_CALLBACK_DATA_TAIL | 分包回传数据的最后一包，可以不设置vpm_callback_data_t::buffer::start_time |

**audio数据结构**
需要根据回传数据找到与之对应的原始录音数据段，所以增加时间戳start_time.

| vpm_audio_buffer_t | 说明 |
| :--- | :--- |
| unsignded int size | 数据长度 |
| vpm_time_stamp_t start_time | 第一帧数据的音频流时间戳，系统启动默认为0, 单位ms |
| void* raw | buffer 指针 |

**回传数据结构**

| vpm_callback_data_t | 说明 |
| :--- | :--- |
| vpm_callback_data_type type | 见 **vpm_callback_data_type_t** |
| vpm_audio_buffer_t buffer | 见 **vpm_audio_buffer_t** |
| float angle | 0.0 ～ 360.0， 语音唤醒和语音asr识别角度 |
| float score | 本次唤醒的得分 [0 - 100] |
| int aec| 是否是aec场景, 1表示当前正在播放|

**角度判定**

* 四麦克

  ![四麦克](http://v9.git.n.xiaomi.com/xulongqiu/doc/raw/master/markdown/assets/images/vpm_sdk_4mic.png)

* 二麦克

  ![两麦克](http://v9.git.n.xiaomi.com/xulongqiu/doc/raw/master/markdown/assets/images/vpm_sdk_2mic.png)

**多通道数据组织方式**
ref|ch1|ch2|...|chn|ref|ch1|ch2|...|chn|ref|ch1|ch2|...|chn

**原始数据**

* 采样率,采样深度和通道数在`init(const vpm_effect_config_t* config)`时通过config-&gt;inputCfg来配置, 对于lx04项目是16k,3ch,16bit;
* 参考信号所在通道会通过config-&gt;ref_ch_index来配置, 0表示第一个通道为参考信号;

**处理后数据**

* 采样率,采样深度和通道数在`init(const vpm_effect_config_t* config)`时通过config-&gt;outputCfg来配置, 对于lx04项目是16k,1ch,16bit;

**关于时间戳**

* 目的: 根据时间戳找出与经过vpm处理后的数据所对应的原始录音数据块，发送给上传模块
* 通过`vpm_process(vpm_audio_buffer_t* input)`向vpm模块发送原始会数据时，忽略input-&gt;start_time的值, 算法内部自动计算累积时间戳;
* vpm模块通过回调向应用传递处理后的数据时，也应该通过buffer-&gt;start_time来标记第一帧数据的流时间戳，这个时间戳是从系统初始化累积接收到的音频流时间戳，并不是实时的系统时间;
* 在数据类型为VPM_CALLBACK_DATA_ALL，VPM_CALLBACK_DATA_HEADER,的时候必须设置start_time，数据类型为VPM_CALLBACK_DATA_MIDDLE, VPM_CALLBACK_DATA_TAIL时可以不设置;

**audio数据块大小**
- 业务层调用vpm_process()给算法发送原始数据时，典型块大小为20ms，采样率16K，则一次发送320frames audio数据
- 算法模块回传处理后的数据时，根据需要自定义数据块大小，建议值为50ms.

> 问题

- **vpm_effect_config_t中wakeup_prefix和wakeup_suffix这两个参数是要设置什么属性?**
  唤醒回传数据中包含有唤醒词前面时长为wakeup_prefix一段录音和唤醒词后面时长为wakeup_suffix一段录音，都通过wakeup_data_callback回传过来,即回传的唤醒词数据包括为: wakeup_prefix|唤醒词|wakeup_suffix

- **回调函数中void _cookie目前看来没有实际作用，这个指针一般要传什么回去?**
  设置为vpm_init(const vpm_effect_config_t_ config)中的config-&gt;priv即可

- **VPM_STATUS_WAKEUP和VPM_STATUS_UNWAKEUP这两个参数什么意思?**
  有两个应用场景:
  　１．用于调试，设置VPM_STATUS_WAKEUP后，算法模块进入唤醒后的处理模式，这个状态用来模拟语音唤醒. 设置VPM_STATUS_UNWAKEUP后退出唤醒模式。
  　２．服务器返回“没有听清楚，请再说一遍”类似的结果时，会设置为VPM_STATUS_WAKEUP，算法模块进入唤醒状态，等待用户语音输入，不需要用户重新唤醒
  这两种用用场景，对于算法模块来说都是一样的，就是我们可以通过vpm_set_status(VPM_STATUS_WAKEUP)使算法模块进入唤醒状态。

- **如果不开启vad声音检测（VPM_PARAS_TYPE_VAD_SWITCH），唤醒后的全部数据都上传吗？这个有时间长度限制吗?**
  不开启vad，那么我们云端会有vad, 我们会根据云端返回结果通过vpm_set_status(VPM_STATUS_UNWAKEUP)来停止asr回传, 算法模块进入到未唤醒状态.

- **VPM_EVENT_WAKE_NORMAL 和 VPM_EVENT_WAKE_ONESHOT 分别在什么情况下触发，唤醒NORMAL和ONESHOT在逻辑上的区别是什么?**
  VPM_EVENT_WAKE_NORMAL: 唤醒后再下发命令，比如，“小爱同学”－&gt;唤醒－&gt; "今天天气怎么样"
  VPM_EVENT_WAKE_ONESHOT: 唤醒词和命令一起下发，　比如　“小爱同学，今天天气怎么样”
  我们需要根据不同的唤醒类型，处理不同业务逻辑。
  对于数据的回传这两种情况是一样的，唤醒词数据通过wakeup_data_callback()回传，指令数据(asr)通过asr_data_callback()回传

- **processed_data_callback()接口用来做什么**
  原始数据经过信号处理后的单通道音频, 主要用来debug, 当唤醒不了的时候可以查看处理后的数据有无异常.



