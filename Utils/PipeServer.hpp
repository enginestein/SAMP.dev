#pragma once
#include "Windows.hpp"
#include <functional>
#include <thread>

#define MAX_CLIENTS		16
#define BUFSIZE			4096
#define PIPE_TIMEOUT	5000

namespace Utils
{ 
	class Serializer; 

	class PipeServer
	{
		typedef struct
		{
			OVERLAPPED	m_Overlapped;
			HANDLE		m_hPipe;
			char		m_szRequest[BUFSIZE],
				m_szReply[BUFSIZE];
			DWORD		m_dwRead,
				m_dwToWrite,
				m_dwState;
			BOOL		m_fPendingIO;
		} PIPEINSTANCE, *LPPIPEINSTANCE;

	public:
		PipeServer(std::function<void(Serializer&, Serializer&)> func);
		~PipeServer();

	private:
		void thread();
		BOOL connectToNewClient(HANDLE hPipe, LPOVERLAPPED lpo);
		void disconnectAndReconnect(DWORD dwIdx);

		PIPEINSTANCE m_Pipes[MAX_CLIENTS];
		HANDLE m_hEvents[MAX_CLIENTS + 1];

		char m_szPipe[MAX_PATH];

		std::thread *m_thread;
		std::function<void(Serializer&, Serializer&)> m_cbCallback;
	};
}
