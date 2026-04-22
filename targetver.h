
#pragma once

// 以下宏定义要求的最低平台。要求的最低平台
// 是具有运行应用程序所需功能的 Windows、Internet Explorer 等产品的
// 最早版本。

// 如果在指定版本或更早版本的平台上必须运行应用程序，则修改下列宏。
// 有关不同平台对应值的最新信息，请参考 MSDN。

#ifndef WINVER                
#define WINVER 0x0501        
#endif

#ifndef _WIN32_WINNT        
#define _WIN32_WINNT 0x0501    
#endif                        

#ifndef _WIN32_WINDOWS        
#define _WIN32_WINDOWS 0x0410 
#endif

#ifndef _WIN32_IE            
#define _WIN32_IE 0x0600    
#endif
