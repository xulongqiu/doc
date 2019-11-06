## 音源焦点抢占协议

作为AI音箱产品，比传统的触屏产品具有更多的交互方式，而且具有更多的音视频体验功能，各个音视频业务之间的切换也更为繁琐．为了达到体验的最优化，各个音视频业务模块需要遵循一定的交互切换规则．

### Launcher与第三方音视频播放器业务切换协议
> 第三方播放器简称为ExtPlayer. Launcher与ExtPlayer或者ExtPlayer与ExtPlayer业务之间的切换控制，使用Android标准的AudioFocus．具体使用应该严格遵循以下规则:

1. ExtPlayer播放时申请```AUDIOFOCUS_GAIN```，包括用户点击ExtPlayer的播放按钮,Launcher调用ExtPlayer的播放接口和ExtPlayer Activity ```onResume```之后开始的播放;
2. ExtPlayer收到```AUDIOFOCUS_LOSS_TRANSIENT_CAN_DUCK``` 应该降低音量播放, 降低为10%;
3. ExtPlayer收到```AUDIOFOCUS_LOSS_TRANSIENT``` 应该暂停播放, 但不要调用```abandonAudioFocus```, 否则其他业务完成后，无法交还焦点;
4. ExtPlayer收到到```AUDIOFOCUS_GAIN```之后继续播放, 并且音量调到100%;
5. ExtPlayer收到```AUDIOFOCUS_LOSS```, 应该暂停播放, 不需要退出播放界面;
6. 用户点击ExtPlayer暂停按钮或者语音暂停, 不需要调用```abandonAudioFocus```;
7. 退出播放界面, 需要调用```abandonAudioFocus```;
8. 在用户主动暂停状态下, 在Activity ```onResume```时不需要继续播放;
9. ExtPlayer收到```AUDIOFOCUS_LOSS```或者```AUDIOFOCUS_LOSS_TRANSIENT```十五分钟后，依然没有继续播放，可关闭播放器．

>　自动暂停, 使用autoPause表示，包括以下几种情况:

1. 弹出来其他页面，ExtPlayer当前播放的Activity收到```onPause```事件后;
2. ExtPlayer收到```AUDIOFOCUS_LOSS_TRANSIENT```事件后，比如唤醒，播放短暂提示音.

> 用户暂停，使用manualPause表示，包括以下几种情况:

1. 用户点击ExtPlayer的暂停按钮;
2. 调用ExtPlayer提供的暂停接口;
3. ExtPlayer收到```AUDIOFOCUS_LOSS```.

> ExtPlayer播放状态切换

1. ExtPlayer的播放状态是有可能从autoPause转换到manualPause的，比如唤醒后语音下发暂停命令，就会从autoPause转换到manualPause．这个时候即使再收到AUDIOFOCUS_GAIN也不应该继续播放，也就是ExtPlayer需要维护是autoPause还是manualPause的状态．
![..](/assets/images/playstateschange.png)
![..](http://v9.git.n.xiaomi.com/xulongqiu/doc/raw/master/markdown/assets/images/playstateschange.png)



