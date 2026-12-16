// Fill out your copyright notice in the Description page of Project Settings.

#include "MyActor.h"

#include <stop_token>
#include <thread>
#include <chrono>

#include "Windows/WindowsHWrapper.h"
#include <winsock2.h>
#include <ws2tcpip.h>
//#pragma comment(lib, "ws2_32")

void NetworkLoop(std::stop_token stop);
void ReceiveLoop(std::stop_token stop, SOCKET listenSocket);

// Sets default values
AMyActor::AMyActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AMyActor::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Log, TEXT("Network Thread Start"));
	
	networkThread = std::jthread(NetworkLoop);
}

// Called every frame
void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

#define SERVERPORT 9000
#define BUFSIZE    1024
#define MAXPLAYER 2
void NetworkLoop(std::stop_token stop)
{
	int retval;

	// 윈속 초기화
	WSADATA wsa;
	if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return;

	// 소켓 생성
	SOCKET listen_sock = socket(AF_INET, SOCK_STREAM, 0);
	if (listen_sock == INVALID_SOCKET) return;

	// bind()
	struct sockaddr_in serveraddr;
	memset(&serveraddr, 0, sizeof(serveraddr));
	serveraddr.sin_family = AF_INET;
	serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);
	serveraddr.sin_port = htons(SERVERPORT);
	retval = bind(listen_sock, (struct sockaddr*)&serveraddr, sizeof(serveraddr));
	if (retval == SOCKET_ERROR)
	{
		int error = WSAGetLastError();

		UE_LOG(LogTemp, Error, TEXT("Bind Failed: %d"), error);

		closesocket(listen_sock);
		WSACleanup();
		return;
	}

	// listen()
	retval = listen(listen_sock, 5);
	if (retval == SOCKET_ERROR) return;

	u_long nonBlocking = 1; // 비차단 소켓 설정값
	if (ioctlsocket(listen_sock, FIONBIO, &nonBlocking) == SOCKET_ERROR) return;

	SOCKET client_sock;
	struct sockaddr_in clientaddr;
	int addrlen;
	while (!stop.stop_requested())
	{		

		// accept()
		addrlen = sizeof(clientaddr);
		client_sock = accept(listen_sock, (struct sockaddr*)&clientaddr, &addrlen);
		if (client_sock == INVALID_SOCKET)
		{
			std::this_thread::sleep_for(
				std::chrono::milliseconds(10));
			continue;
		}

		// 접속한 클라이언트 정보 출력
		char addr[INET_ADDRSTRLEN];
		inet_ntop(AF_INET, &clientaddr.sin_addr, addr, sizeof(addr));
		UE_LOG(LogTemp, Log, TEXT("Client Connected: IP = %hs, 포트 번호=%d"), addr, ntohs(clientaddr.sin_port));

		std::jthread receiveThread(ReceiveLoop, client_sock);
	}

	// 소켓 닫기
	closesocket(listen_sock);

	// 윈속 종료
	WSACleanup();
}

void ReceiveLoop(std::stop_token stop, SOCKET listenSocket)
{
	//int retval;
	SOCKET client_sock = listenSocket;
	struct sockaddr_in clientaddr;
	char addr[INET_ADDRSTRLEN];

	int addrlen = sizeof(clientaddr);
	getpeername(client_sock, (struct sockaddr*)&clientaddr, &addrlen);
	inet_ntop(AF_INET, &clientaddr.sin_addr, addr, sizeof(addr));

	//while (!stop.stop_requested())
	//{
	//
	//}
}

void AMyActor::EndPlay(
	const EEndPlayReason::Type EndPlayReason)
{
	if (networkThread.joinable())
	{
		networkThread.request_stop();
		networkThread.join();
	}

	Super::EndPlay(EndPlayReason);
}
