#pragma once
#include <iostream>
#include <string>
#include <curl/curl.h>
#include <fstream>
#include <memory>
#include <sstream>
#include <thread>
#include <chrono>


#include "../../../../HttpServer/include/utils/JsonUtil.h"
#include"base64.h"


// AISpeechProcessor类，封装了与百度语音识别和合成API交互的逻辑
class AISpeechProcessor {
public:
    AISpeechProcessor(const std::string& clientId,
                      const std::string& clientSecret,
                      const std::string& cuid = "RZjSQGzNaA8EFWf6rvuHEKDh9i4XJIV9") //用户唯一标识，需要更改成自身标识
        : m_client_id(clientId), m_client_secret(clientSecret), m_cuid(cuid) 
    {
        m_token = getAccessToken();
    }

    // 语音识别
    std::string recognize(const std::string& speechData,const std::string& format = "pcm",int rate = 16000,int channel = 1);

    // 语音合成
    std::string synthesize(const std::string& text,const std::string& format = "mp3-16k",const std::string& lang = "zh",int speed = 5,int pitch = 5,int volume = 5); 


private:
    std::string m_client_id; // API Key
    std::string m_client_secret; // Secret Key
    std::string m_cuid; // 用户唯一标识，建议使用机器 MAC 地址或 IMEI 码，长度为60字符以内
    std::string m_token; // Access Token，调用API前需要获取并更新

    // 获取 Access Token
    std::string getAccessToken();

};
