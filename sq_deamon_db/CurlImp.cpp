#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "curl\curl.h"

#include "CurlImp.h"

typedef struct _curl_resp
{
	char *buffer;
	size_t length;
	size_t max_length;
} curl_resp;


static size_t write_data(void *buffer, size_t size, size_t nmemb, void *userp)
{
	curl_resp *cr = (curl_resp *)userp;

	if (cr->max_length <= cr->length + size * nmemb)
	{
		cr->max_length += size * nmemb + 0x10000;
		cr->buffer = (char *)realloc(cr->buffer, cr->max_length);
		if (!cr->buffer)
		{
			printf("out of resouce!");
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

char *curl_http_post(const char* url, const char* data, int size, int timeout, int *errcode)
{
	CURL *handle;
	CURLcode cc;
	curl_resp cr;
	struct curl_slist *headers = NULL;

	*errcode = 0;

	curl_global_init(CURL_GLOBAL_DEFAULT);

	handle = curl_easy_init();
	if (!handle)
	{
		printf("failed init curl handle!\n");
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

	curl_easy_setopt(handle, CURLOPT_HTTPHEADER, headers);

	cc = curl_easy_perform(handle);
	if (cc != CURLE_OK)
	{
		//log_error("failed perform curl easy!errcode:%d", cc);
		printf("failed perform curl easy!errcode:%s\n");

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

