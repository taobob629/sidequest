#pragma once

char *curl_http_post(const char* url, const char* data, int size, int timeout, int *errcode);
