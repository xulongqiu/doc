## Crash之SIGSEGV_ACCERR

对于在嵌入式设备上进行native层开发的同学们，不可避免的会遇到native层的crash. 今天就现身说法，通过一个实际的例子一步步来分析ACCERR类型的crash。
本文假设大家对寄存器，内存，栈的概念已经了解，对arm的汇编语言不了解也没有关系，在文中遇到的会逐一翻译讲解.

### 0X1 crash 栈
```bash
backtrace:
#00 pc 00000000003edb44  /data/app/~~sfQiDfW00PcyepRbehy4tw==/com.smile.gifmaker-WD5IKQhxhn5V9sWbNZ0GlA==/lib/arm64/libksvideorendersdkjni.so (BuildId: 2c957c9f55e6fe99293cd19824bf0956)
#01 pc 00000000003ee1fc  /data/app/~~sfQiDfW00PcyepRbehy4tw==/com.smile.gifmaker-WD5IKQhxhn5V9sWbNZ0GlA==/lib/arm64/libksvideorendersdkjni.so (BuildId: 2c957c9f55e6fe99293cd19824bf0956)
#02 pc 0000000000285d98  /data/app/~~sfQiDfW00PcyepRbehy4tw==/com.smile.gifmaker-WD5IKQhxhn5V9sWbNZ0GlA==/lib/arm64/libksvideorendersdkjni.so (Java_com_kwai_video_editorsdk2_EditorSdk2Utils_getUserInfoFromSEINative+80) (BuildId: 2c957c9f55e6fe99293cd19824bf0956)
```
当系统遇到crash后，系统日志会输出类似上面的调用栈信息。 从这个栈信息上我们可以知道crash出现在libksvideorendersdkjni.so动态库中.

### 0X2工具/文件准备
我们面对的除了源码就是二进制文件，因此需要借助一些工具方便分析问题； 同时操作系统一般会获取crash时的上下文信息，已提供分析问题必要的一些信息。
#### 0X21 带有symbol的动态库
#### 0X22 Android Tombstones文件
#### 0X23 objdump和addr2line

### 参考资料
*  [诊断原生代码崩溃问题](https://source.android.google.cn/devices/tech/debug/native-crash)
*  [arm64 架构之入栈/出栈操作](https://juejin.cn/post/6844903816362459144)