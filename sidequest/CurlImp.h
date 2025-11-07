#pragma once

#ifdef __cplusplus
extern "C" {
#endif

//typedef void(*http_req_cb)(std::string& data, int code);
//
//typedef void(*http_download_cb)(int code);

typedef std::function<void(std::string&, int)> http_req_cb;
typedef std::function<void(int)> http_download_cb;



int curl_download(const char* url, int timeout, FILE *fd);
char *curl_post(const char* url, const char* data, int size, int timeout);
char *curl_http_post(const char* url, const char* data, int size, int timeout, int *errcode);

void AysncHttpPost(std::string &url, std::string &param, int timeout, http_req_cb resp_cb);

void AysncHttpDownload(std::string& url, int timeout, FILE *fd, http_req_cb resp_cb);
#ifdef __cplusplus
}
#endif
