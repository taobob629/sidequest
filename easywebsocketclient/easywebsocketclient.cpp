// easywebsocketclient.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"


#include "easywsclient.h"
//#include "easywsclient.cpp" // <-- include only if you don't want compile separately
#ifdef _WIN32
#pragma comment( lib, "ws2_32" )
#include <WinSock2.h>
#endif
#include <assert.h>
#include <stdio.h>
#include <string>

using easywsclient::WebSocket;
static WebSocket::pointer ws = NULL;

void handle_message(const std::string & message)
{
	printf(">>> %s\n", message.c_str());
	if (message == "world") { ws->close(); }
}

int main()
{
#ifdef _WIN32
	INT rc;
	WSADATA wsaData;

	rc = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (rc) {
		printf("WSAStartup Failed.\n");
		return 1;
	}
#endif

	ws = WebSocket::from_url("ws://114.117.239.220:8081/websocket/5/192.168.0.10");
	assert(ws);
	ws->send("hello world");
	while (ws->getReadyState() != WebSocket::CLOSED) {
		ws->poll();
		ws->dispatch(handle_message);
	}
	delete ws;
#ifdef _WIN32
	WSACleanup();
#endif
	return 0;
}

