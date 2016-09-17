#include "InputManager.h"
#include "../Events/EventManager.h"
#include "../FTJ_Console.h"

#include <assert.h>
#include <windowsx.h>

namespace FTJ
{
#pragma region PARTE1_SINGLETON

	//--------------------------------------------------------------------------------
	//Por Hacer:
	//declarar la instancia de la clase

	//--------------------------------------------------------------------------------
	
	//Por Hacer:
	//Retornar instancia, de NO haber una imprimir mensaje propuesto
	CInputManager*  CInputManager::GetInstance() 
	{
		bool nohayInstancia = true;
		if (nohayInstancia)
		{
			Console::Log("call to CInputManager::GetInstance() before being CreateInstance()");
			assert(0); // 
		}
		return 0;
	}
	//--------------------------------------------------------------------------------
	//Por Hacer:
	//De NO haber una instancia, crearla
	void CInputManager::CreateInstance() {
	}
	//--------------------------------------------------------------------------------
	//Por Hacer:
	//De haber una instancia, destruirla y asignar el puntero a NULL
	void CInputManager::DestroyInstance() {

	}
	//--------------------------------------------------------------------------------
	CInputManager::CInputManager() {
		// clear all the keys and mouse info
		ZeroMemory(&m_Keys[0], 256 * sizeof(tKey));
		ZeroMemory(&m_tMouse, sizeof(m_tMouse));
	}
	//--------------------------------------------------------------------------------
	CInputManager::~CInputManager() {}
	//--------------------------------------------------------------------------------
	
#pragma endregion
	
#pragma region PARTE2_ACTIVACION_DE_TECLAS

	void CInputManager::ActivateKey(const unsigned char VKcode) 
	{
		if (m_Keys[VKcode].unRefCount == 0) 
		{
			// Por hacer: 
			//agregar como parte del vector de Teclas Activas - m_ActiveKeys
			
			EVENTID emptyName;
			emptyName.clear();
			m_ActiveKeyPressEvents.push_back(emptyName);
			m_ActiveKeyDownEvents.push_back(emptyName);
			m_ActiveKeyReleaseEvents.push_back(emptyName);
		}

		++m_Keys[VKcode].unRefCount;
	}
	//--------------------------------------------------------------------------------
	void CInputManager::DeActivateKey(const unsigned char VKcode) {
		//ensure the key is active
		if (m_Keys[VKcode].unRefCount > 0) {
			--m_Keys[VKcode].unRefCount;

			if (m_Keys[VKcode].unRefCount == 0) {

				for (unsigned int i = 0; i < m_ActiveKeys.size(); ++i) {
					if (m_ActiveKeys[i] == VKcode) {
						// remove from active list
						m_ActiveKeys.erase(m_ActiveKeys.begin() + i);
						// reset actual key
						m_Keys[VKcode].nKeyState = KEY_CLEAR;
						m_Keys[VKcode].fHeldDuration = 0.f;
						// remove event set
						m_ActiveKeyPressEvents.erase(m_ActiveKeyPressEvents.begin() + i);
						m_ActiveKeyDownEvents.erase(m_ActiveKeyDownEvents.begin() + i);
						m_ActiveKeyReleaseEvents.erase(m_ActiveKeyReleaseEvents.begin() + i);
						return;
					}
				}
			}
		}
	}
	
#pragma endregion

#pragma region PARTE3_KEY_BINDING
	
	//--------------------------------------------------------------------------------
	EVENTID CInputManager::BindKeyEvent(const unsigned char VKcode, eKeyStates keyState, EVENTID EventToThrow) {
		assert(keyState < KEY_PRESS || keyState > KEY_RELEASE);
		unsigned int unActiveKeyIndex = 0;
		// locate proper key
		for (; unActiveKeyIndex < m_ActiveKeys.size(); ++unActiveKeyIndex)
			if (m_ActiveKeys[unActiveKeyIndex] == VKcode)
				break;

		if (unActiveKeyIndex == m_ActiveKeys.size())
			ActivateKey(VKcode);

		switch (keyState) {
		case KEY_PRESS: {
			if (m_ActiveKeyPressEvents[unActiveKeyIndex].empty())
				m_ActiveKeyPressEvents[unActiveKeyIndex] = EventToThrow;
			return m_ActiveKeyPressEvents[unActiveKeyIndex];
		}
						break;
		case KEY_DOWN: {
			if (m_ActiveKeyDownEvents[unActiveKeyIndex].empty())
				m_ActiveKeyDownEvents[unActiveKeyIndex] = EventToThrow;
			return m_ActiveKeyDownEvents[unActiveKeyIndex];
		}
					   break;
		case KEY_RELEASE: {
			if (m_ActiveKeyReleaseEvents[unActiveKeyIndex].empty())
				m_ActiveKeyReleaseEvents[unActiveKeyIndex] = EventToThrow;
			return m_ActiveKeyReleaseEvents[unActiveKeyIndex];
		}
						  break;
		};
		return EventToThrow;
	}
	//--------------------------------------------------------------------------------
	//Por Hacer:
	//Muy parecido a la funcion BindKeyEvent, pero solo para los PressEent
	EVENTID CInputManager::BindKeyPressEvent(const unsigned char VKcode, EVENTID EventToThrow) {
		
		return "Por Hacer: BindKeyPressEvent";
	}
	//--------------------------------------------------------------------------------
	//Por Hacer:
	//Muy parecido a la funcion BindKeyEvent, pero solo para los DownEvent
	EVENTID CInputManager::BindKeyDownEvent(const unsigned char VKcode, EVENTID EventToThrow) {
		return "Por Hacer: BindKeyDownEvent";
	}
	//--------------------------------------------------------------------------------
	//Por Hacer:
	//Muy parecido a la funcion BindKeyEvent, pero solo para los ReleaseEvent
	EVENTID CInputManager::BindKeyReleaseEvent(const unsigned char VKcode, EVENTID EventToThrow) {
		return "Por Hacer: BindKeyReleaseEvent";
	}
	//--------------------------------------------------------------------------------
	void CInputManager::UnBindKeyEvent(const unsigned char VKcode, eKeyStates keyState) {
		assert(keyState < KEY_PRESS || keyState > KEY_RELEASE);
		// locate proper key
		for (unsigned int i = 0; i < m_ActiveKeys.size(); ++i)
			if (m_ActiveKeys[i] == VKcode)
			{
				switch (keyState)
				{
				case KEY_PRESS:
					m_ActiveKeyPressEvents[i].clear();
					break;
				case KEY_DOWN:
					m_ActiveKeyDownEvents[i].clear();
					break;
				case KEY_RELEASE:
					m_ActiveKeyReleaseEvents[i].clear();
					break;
				};
			}
	}
	//--------------------------------------------------------------------------------
	
#pragma endregion
	
	void CInputManager::KeyDown(const unsigned char VKcode) {
		if (m_Keys[VKcode].nKeyState == KEY_CLEAR || m_Keys[VKcode].nKeyState == KEY_UP)
			m_Keys[VKcode].nKeyState = KEY_PRESS;
	}
	//--------------------------------------------------------------------------------
	void CInputManager::KeyUp(unsigned char VKcode) {
		if (m_Keys[VKcode].nKeyState > KEY_CLEAR) {
			m_Keys[VKcode].nKeyState = KEY_RELEASE;
			m_Keys[VKcode].fHeldDuration = 0.f;
		}
	}
	//--------------------------------------------------------------------------------
	bool CInputManager::HandleWindowMessages(const UINT uMsg, const WPARAM wParam, const LPARAM lParam) 
	{

		switch (uMsg) 
		{
#pragma region PARTE5_MOUSEEVENTS
			// left mouse button
		case WM_LBUTTONDOWN: {
			//Por Hacer:
			//Modificar estado de la tecla/boton
			break;
		}
		case WM_LBUTTONUP: {
			//Por Hacer:
			//Modificar estado de la tecla/boton
			break;
		}
			// right mouse button
		case WM_RBUTTONDOWN: {
			//Por Hacer:
			//Modificar estado de la tecla/boton
			break;
		}
		case WM_RBUTTONUP: {
			//Por Hacer:
			//Modificar estado de la tecla/boton
			break;
		}
			// middle mouse button
		case WM_MBUTTONDOWN: {
			//Por Hacer:
			//Modificar estado de la tecla/boton
			break;
		}
		case WM_MBUTTONUP: {
			//Por Hacer:
			//Modificar estado de la tecla/boton
			break;
		}
#pragma endregion
						   // X mouse button
		case WM_XBUTTONDOWN:
		{
			switch (LOWORD(wParam)) {
			case MK_XBUTTON1: {
				KeyDown(VK_XBUTTON1);
				break;
			}
			case MK_XBUTTON2: {
				KeyDown(VK_XBUTTON2);
				break;
			}
			}
			break;
		}
		case WM_XBUTTONUP: {
			switch (wParam) {
			case MK_XBUTTON1: {
				KeyUp(VK_XBUTTON1);
				break;
			}
			case MK_XBUTTON2: {
				KeyUp(VK_XBUTTON2);
				break;
			}
			}
			break;
		}
						   // mousewheel
		case WM_MOUSEWHEEL: {
			if ((short)(HIWORD(wParam)) > 0) {
				ScrollUp();
			}
			else {
				ScrollDown();
			}
			break;
		}
							// keyboard
		case WM_KEYDOWN: {
			KeyDown(unsigned char(wParam & 0xFF));
			break;
		}
		case WM_KEYUP: {
			KeyUp(unsigned char(wParam & 0xFF));
			break;
		}
		case WM_MOUSEMOVE: {
			m_tMouse.x = GET_X_LPARAM(lParam);
			m_tMouse.y = GET_Y_LPARAM(lParam);
			break;
		}
		case WM_SYSKEYDOWN: {
			// full screen
			KeyDown(VK_LMENU);
			KeyDown(unsigned char(wParam & 0xFF));
			if (VK_RETURN == (unsigned char(wParam & 0xFF)) && !(lParam & 0xA0)) {
				//EventManager()->SendEvent("OnFullScreen",0,CEventManager::eEventInstant);
			}

			else if (VK_F4 == (unsigned char(wParam & 0xFF)) && !(lParam & 0xA0))
				PostQuitMessage(0);
			else
				break;
		}
		case WM_SYSKEYUP: {
			if (lParam & 0x2000000) {
				KeyUp(VK_LMENU);
				m_Keys[wParam & 0xFF].nKeyState = KEY_DOWN;
			}
			else {
				KeyUp(unsigned char(wParam & 0xFF));
			}
			break;
		}
		case WM_NCMOUSELEAVE: {
			// reset the mouse buttons if it leaves the window bounds
			KeyUp(VK_LBUTTON);
			KeyUp(VK_RBUTTON);
			KeyUp(VK_MBUTTON);
			KeyUp(VK_XBUTTON1);
			KeyUp(VK_XBUTTON2);
			break;
		}
		default: {
			return true;
		}
		}
		return false;
	}
	//--------------------------------------------------------------------------------
	void CInputManager::ResetInput() {
		for (unsigned int i = 0; i < m_ActiveKeys.size(); ++i) {
			KeyUp(m_ActiveKeys[i]);
		}
	}
	
#pragma region PARTE4_KEYEVENTS_&_MOUSE
	//--------------------------------------------------------------------------------
	//Por Hacer:
	//Enviar eventos correspondientes al estado de la tecla
	void CInputManager::UpdateKeyStates(const float fDeltaTime) {
		// any-key handling

		for (unsigned int i = 0; i < m_ActiveKeys.size(); ++i)
		{
			tKey& key = m_Keys[m_ActiveKeys[i]];
			switch (key.nKeyState)
			{
			case KEY_PRESS: 
			{
 				m_Keys[m_ActiveKeys[i]].nKeyState = KEY_DOWN;
				//Por Hacer:
				//Enviar evento KeyPress

				break;
			}
			case KEY_DOWN: {
				m_Keys[m_ActiveKeys[i]].fHeldDuration += fDeltaTime;
				//Por Hacer:
				//Enviar evento KeyDown

				break;
			}
			case KEY_RELEASE: {
				m_Keys[m_ActiveKeys[i]].nKeyState = KEY_UP;
				//Por Hacer:
				//Enviar evento KeyRelease
				break;
			}
			}
		}
		//Por Hacer:
		//Actualizar posicion del mouse

	}
#pragma endregion

	//--------------------------------------------------------------------------------
	const CInputManager::eKeyStates CInputManager::GetKeyState(const unsigned char VKcode) const {
		return m_Keys[VKcode].nKeyState;
	}
	//--------------------------------------------------------------------------------
	const bool CInputManager::GetKeyDown(const unsigned char VKcode) const {
		return (m_Keys[VKcode].nKeyState == KEY_DOWN) ? true : false;
	}
	//--------------------------------------------------------------------------------
	const bool CInputManager::GetKeyUp(const unsigned char VKcode) const {
		return (m_Keys[VKcode].nKeyState == KEY_UP) ? true : false;
	}
	//--------------------------------------------------------------------------------
	const bool CInputManager::GetKeyRelease(const unsigned char VKcode)	const {
		return (m_Keys[VKcode].nKeyState == KEY_RELEASE) ? true : false;
	}
	//--------------------------------------------------------------------------------
	const bool CInputManager::GetKeyPress(const unsigned char VKcode) const {
		return (m_Keys[VKcode].nKeyState == KEY_PRESS) ? true : false;
	}
	//--------------------------------------------------------------------------------

}