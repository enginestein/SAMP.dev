#pragma once
#include "Windows.hpp"

namespace Utils
{
	namespace NakedHook
	{
		class NakedHook
		{
			UCHAR*	m_pOrigData = nullptr;
			BYTE*	m_pTarget = nullptr;
			DWORD	m_To = 0;
			SIZE_T	m_Len = 0;
			BOOL	m_IsApplied = FALSE;

		public:
			NakedHook();

		~NakedHook();

			void init(BYTE* pTarget, DWORD dwTo, SIZE_T Len);

			BOOL remove();
			BOOL apply();

			BOOL  applied() const { return m_IsApplied; }
			DWORD jmp() const { return (DWORD)m_pTarget + m_Len; }
		};
	}
}
