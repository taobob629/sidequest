#include "stdafx.h"
#include <thread>
mutex curl_mutex;

using namespace netfish;


typedef struct _curl_resp
{
	char *buffer;
	size_t length;
	size_t max_length;
} curl_resp;

typedef struct _download_resp {
	FILE* fd;
	long length;
}download_resp;

static size_t write_data(void *buffer, size_t size, size_t nmemb, void *userp)
{
	curl_resp *cr = (curl_resp *)userp;

	if (cr->max_length <= cr->length + size * nmemb)
	{
		cr->max_length += size * nmemb + 0x10000;
		cr->buffer = (char *)realloc(cr->buffer, cr->max_length);
		if (!cr->buffer)
		{
			QLOG_ERR(L"out of resouce!");
		}
	}

	if (cr->buffer)
	{
		memcpy(cr->buffer + cr->length, buffer, size * nmemb);
		cr->length += size * nmemb;
		cr->buffer[cr->length] = 0;
	}

	return size * nmemb;
}

static size_t file_download(void *buffer, size_t size, size_t nmemb, void *stream)
{

	download_resp *out = (download_resp *)stream;

	if (out && !out->fd)
	{
		return -1;
	}

	out->length += size * nmemb;

	return fwrite(buffer, size, nmemb, out->fd);
}

char *curl_http_post(const char* url, const char* data, int size, int timeout, int *errcode)
{
	CURL *handle;
	CURLcode cc;
	curl_resp cr;
	struct curl_slist *headers = NULL;

	std::lock_guard<std::mutex> sbguard(curl_mutex);

	*errcode = 0;

	curl_global_init(CURL_GLOBAL_DEFAULT);

	handle = curl_easy_init();
	if (!handle)
	{
		QLOG_ERR(L"failed init curl handle!");
		curl_global_cleanup();

		*errcode = -1;

		return NULL;
	}

	memset(&cr, 0, sizeof(cr));

	curl_easy_setopt(handle, CURLOPT_URL, url);
	curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, write_data);
	curl_easy_setopt(handle, CURLOPT_WRITEDATA, &cr);
	curl_easy_setopt(handle, CURLOPT_TIMEOUT, timeout);

	curl_easy_setopt(handle, CURLOPT_POSTFIELDS, data);
	curl_easy_setopt(handle, CURLOPT_POSTFIELDSIZE, size);
	curl_easy_setopt(handle, CURLOPT_POST, 1);

	headers = curl_slist_append(headers, "Content-Type:application/json;charset=UTF-8");
	headers = curl_slist_append(headers, "Connection: close");
	map<string, string> headerList = SysCfg::getInstance()->get_req_header();

	for (std::map<string, string>::iterator it = headerList.begin(); it != headerList.end(); ++it) {
		string content = it->first + ":" + it->second;
		headers = curl_slist_append(headers, content.c_str());
	}


	curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers);

	cc = curl_easy_perform(handle);
	if (cc != CURLE_OK)
	{
		//log_error("failed perform curl easy!errcode:%d", cc);
		QLOG_ERR(L"failed perform curl easy!errcode:{0}") << cc;

		if (cr.buffer)
		{
			free(cr.buffer);
			cr.buffer = NULL;
		}

		*errcode = cc;

	}

	if (headers)
		curl_slist_free_all(headers);
	if (handle)
		curl_easy_cleanup(handle);

	curl_global_cleanup();

	return cr.buffer;
}

char *curl_post(const char* url, const char* data, int size, int timeout)
{
	CURL *handle;
	CURLcode cc;
	curl_resp cr;
	struct curl_slist *headers = NULL;

	std::lock_guard<std::mutex> sbguard(curl_mutex);

	curl_global_init(CURL_GLOBAL_DEFAULT);

	handle = curl_easy_init();
	if (!handle)
	{
		QLOG_ERR(L"failed init curl handle!");
		curl_global_cleanup();

		return NULL;
	}

	memset(&cr, 0, sizeof(cr));

	curl_easy_setopt(handle, CURLOPT_URL, url);
	curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, write_data);
	curl_easy_setopt(handle, CURLOPT_WRITEDATA, &cr);
	curl_easy_setopt(handle, CURLOPT_TIMEOUT, timeout);

	curl_easy_setopt(handle, CURLOPT_POSTFIELDS, data);
	curl_easy_setopt(handle, CURLOPT_POSTFIELDSIZE, size);
	curl_easy_setopt(handle, CURLOPT_POST, 1);

	headers = curl_slist_append(headers, "Content-Type:application/json;charset=UTF-8");
	headers = curl_slist_append(headers, "Connection: close");
	
	map<string, string> headerList = SysCfg::getInstance()->get_req_header();

	for (std::map<string, string>::iterator it = headerList.begin(); it != headerList.end(); ++it) {
		string content = it->first + ":" + it->second;
		headers = curl_slist_append(headers,content.c_str());
	}

	curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers);

	cc = curl_easy_perform(handle);
	if (cc != CURLE_OK)
	{
		//log_error("failed perform curl easy!errcode:%d", cc);
		QLOG_ERR(L"failed perform curl easy!errcode:{0}") << cc;

		if (cr.buffer)
		{
			free(cr.buffer);
			cr.buffer = NULL;
		}
	}

	if (headers)
		curl_slist_free_all(headers);
	if (handle)
		curl_easy_cleanup(handle);

	curl_global_cleanup();

	return cr.buffer;
}

int curl_download(const char* url, int timeout,FILE *fd)
{
	CURL *handle;
	CURLcode cc;
	download_resp cr;

	std::lock_guard<std::mutex> sbguard(curl_mutex);

	curl_global_init(CURL_GLOBAL_DEFAULT);

	handle = curl_easy_init();
	if (!handle)
	{
		QLOG_ERR(L"failed init curl handle!");
		curl_global_cleanup();

		return -1;
	}

	memset(&cr, 0, sizeof(cr));
	cr.fd = fd;
	cr.length = 0;


	curl_easy_setopt(handle, CURLOPT_URL, url);
	curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, file_download);
	curl_easy_setopt(handle, CURLOPT_WRITEDATA, &cr);
	curl_easy_setopt(handle, CURLOPT_TIMEOUT, timeout);
	

	curl_easy_setopt(handle, CURLOPT_VERBOSE, 1);

	cc = curl_easy_perform(handle);
	if (cc != CURLE_OK)
	{
		//log_error("failed perform curl easy!errcode:%d", cc);
		QLOG_ERR(L"failed perform curl easy!errcode:{0}") << cc;

		return cc;
	}

	int status;

	cc = curl_easy_getinfo(handle, CURLINFO_HTTP_CODE, &status);


	if (handle)
		curl_easy_cleanup(handle);

	curl_global_cleanup();

	if (status != 200) {
		return -1;
	}

	
	return cc;
}



void curl_http_post2(const char* url, const char* data, int size, int timeout, http_req_cb resp_cb)
{
	CURL *handle;
	CURLcode cc;
	curl_resp cr;
	struct curl_slist *headers = NULL;
	std::string resp_data;

	std::lock_guard<std::mutex> sbguard(curl_mutex);

	curl_global_init(CURL_GLOBAL_DEFAULT);

	handle = curl_easy_init();
	if (!handle)
	{
		QLOG_ERR(L"failed init curl handle!");
		curl_global_cleanup();
		if (resp_cb) resp_cb(resp_data, -1);

		return ;
	}

	memset(&cr, 0, sizeof(cr));

	curl_easy_setopt(handle, CURLOPT_URL, url);
	curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, write_data);
	curl_easy_setopt(handle, CURLOPT_WRITEDATA, &cr);
	curl_easy_setopt(handle, CURLOPT_TIMEOUT, timeout);

	curl_easy_setopt(handle, CURLOPT_POSTFIELDS, data);
	curl_easy_setopt(handle, CURLOPT_POSTFIELDSIZE, size);
	curl_easy_setopt(handle, CURLOPT_POST, 1);

	headers = curl_slist_append(headers, "Content-Type:application/json;charset=UTF-8");
	curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers);

	cc = curl_easy_perform(handle);
	if (cc != CURLE_OK)
	{
		//log_error("failed perform curl easy!errcode:%d", cc);
		QLOG_ERR(L"failed perform curl easy!errcode:{0}") << cc;

		if (cr.buffer)
		{
			free(cr.buffer);
			cr.buffer = NULL;
		}
		if (resp_cb) resp_cb(resp_data, cc);

	}

	if (headers)
		curl_slist_free_all(headers);
	if (handle)
		curl_easy_cleanup(handle);

	curl_global_cleanup();

	resp_data = cr.buffer;
	
	if (resp_cb) resp_cb(resp_data, cc);
}
void AysncHttpPost(std::string &url, string &param, int timeout, http_req_cb resp_cb) {
	std::thread task(curl_http_post2, url.c_str(), param.c_str(), (int)strlen(param.c_str()), timeout, resp_cb);
}

void curl_download2(const char* url, int timeout, FILE *fd,http_download_cb download_cb)
{
	CURL *handle;
	CURLcode cc;
	download_resp cr;

	std::lock_guard<std::mutex> sbguard(curl_mutex);

	curl_global_init(CURL_GLOBAL_DEFAULT);

	handle = curl_easy_init();
	if (!handle)
	{
		QLOG_ERR(L"failed init curl handle!");
		curl_global_cleanup();
		if (download_cb) download_cb(-1);
		return ;
	}

	memset(&cr, 0, sizeof(cr));
	cr.fd = fd;

	curl_easy_setopt(handle, CURLOPT_URL, url);
	curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, file_download);
	curl_easy_setopt(handle, CURLOPT_WRITEDATA, &cr);
	curl_easy_setopt(handle, CURLOPT_TIMEOUT, timeout);

	curl_easy_setopt(handle, CURLOPT_VERBOSE, 1);

	cc = curl_easy_perform(handle);
	if (cc != CURLE_OK)
	{
		//log_error("failed perform curl easy!errcode:%d", cc);
		QLOG_ERR(L"failed perform curl easy!errcode:{0}") << cc;

		return;
	}

	if (handle)
		curl_easy_cleanup(handle);

	curl_global_cleanup();

	if (download_cb) download_cb(cc);
}

void AysncHttpDownload(std::string &url, int timeout, FILE *fd, http_download_cb download_cb) {
	std::thread task(curl_download2, url.c_str(), timeout,fd, download_cb);
}
