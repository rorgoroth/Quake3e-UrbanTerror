/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Quake III Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
// win_input.c -- win32 mouse code
// 02/21/97 JCB Added extended DirectInput code to support external controllers.

#include "../client/client.h"
#include "win_local.h"
#include "glw_win.h"


typedef struct {
	int			oldButtonState;

	qboolean	mouseActive;
	qboolean	mouseInitialized;
} WinMouseVars_t;

static WinMouseVars_t s_wmv;

static POINT window_center;
static POINT client_center;


cvar_t	*in_minimize;
cvar_t	*in_nograb;

cvar_t	*in_mouse;
cvar_t  *in_logitechbug;

// forward-referenced functions

/*
============================================================

WIN32 MOUSE CONTROL

============================================================
*/


/*
================
IN_MouseActive
================
*/
qboolean IN_MouseActive( void )
{
	return ( s_wmv.mouseActive && in_nograb->integer == 0 );
}


/*
================
IN_UpdateWindow

Called when window gets resized/moved
Updates window center and clip region
================
*/
void IN_UpdateWindow( RECT *window_rect, qboolean updateClipRegion )
{
	RECT rect;

	if ( !window_rect )
		window_rect = &rect;

	if ( GetClientRect( g_wv.hWnd, window_rect ) ) {
		POINT pos;
		int sx = 0, sy = 0;

		pos.x = window_rect->left;
		pos.y = window_rect->top;
		ClientToScreen( g_wv.hWnd, &pos );
		window_rect->left = pos.x;
		window_rect->top = pos.y;
		window_rect->right += pos.x;
		window_rect->bottom += pos.y;

		// do not overlap with taskbar
		if ( window_rect->bottom > glw_state.workArea.bottom )
			window_rect->bottom = glw_state.workArea.bottom;
		// ... and with 90 degrees clockwise rotation
		if ( window_rect->right > glw_state.workArea.right )
			window_rect->right = glw_state.workArea.right;

		if ( window_rect->top < glw_state.workArea.top )
			sy = glw_state.workArea.top - window_rect->top;

		if ( window_rect->left < glw_state.workArea.left )
			sx = glw_state.workArea.left - window_rect->left;

		client_center.x = (window_rect->right - window_rect->left + sx) / 2;
		client_center.y = (window_rect->bottom - window_rect->top + sy) / 2;
		window_center = client_center;
		ClientToScreen( g_wv.hWnd, &window_center );

	} else {
		if ( !GetWindowRect( g_wv.hWnd, window_rect ) )
			return;
		window_center.x = ( window_rect->right + window_rect->left )/2;
		window_center.y = ( window_rect->top + window_rect->bottom )/2;
		client_center = window_center;
		ScreenToClient( g_wv.hWnd, &client_center );
	}

	if ( updateClipRegion && s_wmv.mouseActive && gw_active ) {
		ClipCursor( window_rect );
	}
}


/*
================
IN_CaptureMouse
================
*/
static void IN_CaptureMouse( const RECT *clipRect )
{
	CURSORINFO ci;

	ClipCursor( clipRect );
	SetCursorPos( window_center.x, window_center.y );
	SetCapture( g_wv.hWnd );

	memset( &ci, 0, sizeof( ci ) );
	ci.cbSize = sizeof( CURSORINFO );
	if ( GetCursorInfo( &ci ) ) {
		if ( ci.flags == CURSOR_SHOWING ) {
			while ( ShowCursor( FALSE ) >= 0 )
				;
		}
	} else {
		while ( ShowCursor( FALSE ) >= 0 )
			;
	}
}


/*
================
IN_ActivateWin32Mouse
================
*/
static void IN_ActivateWin32Mouse( void )
{
	RECT window_rect;
	IN_UpdateWindow( &window_rect, qfalse );
	IN_CaptureMouse( &window_rect );
}


/*
================
IN_DeactivateWin32Mouse
================
*/
static void IN_DeactivateWin32Mouse( void )
{
	CURSORINFO ci;

	if ( !gw_minimized ) {
		IN_UpdateWindow( NULL, qfalse );
		SetCursorPos( window_center.x, window_center.y );
	}

	ReleaseCapture();
	ClipCursor( NULL );

	memset( &ci, 0, sizeof( ci ) );
	ci.cbSize = sizeof( CURSORINFO );
	if ( GetCursorInfo( &ci ) ) {
		if ( ci.flags == 0 ) {
			while ( ShowCursor( TRUE ) < 0 )
				;
		}
	} else {
		while ( ShowCursor( TRUE ) < 0 )
			;
	}
}


/*
================
IN_Win32Mouse
================
*/
static void IN_Win32Mouse( int *mx, int *my )
{
	POINT		current_pos;

	// find mouse movement
	GetCursorPos( &current_pos );

	*mx = current_pos.x - window_center.x;
	*my = current_pos.y - window_center.y;
}


/*
============================================================

RAW INPUT MOUSE CONTROL

============================================================
*/
#define ISWINXP(sys) (sys.dwPlatformId==VER_PLATFORM_WIN32_NT && \
	((sys.dwMajorVersion==5 && sys.dwMinorVersion>=1)||(sys.dwMajorVersion>5)))

typedef UINT (WINAPI *PGRRID)(PRAWINPUTDEVICE pRawInputDevices, PUINT puiNumDevices, UINT cbSize);
typedef BOOL (WINAPI *PRRID)(PCRAWINPUTDEVICE pRawInputDevices, UINT uiNumDevices, UINT cbSize);
typedef UINT (WINAPI *PGRID)(HRAWINPUT hRawInput, UINT uiCommand, LPVOID pData, PUINT pcbSize, UINT cbSizeHeader);

static	PGRRID	GRRID;
static	PRRID	RRID;
static	PGRID	GRID;

static	BOOL	raw_inited = FALSE;
static	BOOL	raw_activated = FALSE;


/*
================
IN_InitRawMouse
================
*/
static BOOL IN_InitRawMouse( void ) {

	HMODULE dll;

#ifndef idx64
	if ( !ISWINXP( g_wv.osversion ) ) {
		return FALSE; // operating system is not supported
	}
#endif

	if ( raw_inited ) {
		return TRUE; // already inited
	}

	GRRID = NULL;
	RRID  = NULL;
	GRID  = NULL;

	dll = GetModuleHandle( T("user32") ); // should always success
	if ( !dll ) {
		return FALSE;
	}

	GRRID = (PGRRID) GetProcAddress( dll, "GetRegisteredRawInputDevices" );
	RRID  = (PRRID) GetProcAddress( dll, "RegisterRawInputDevices" );
	GRID  = (PGRID) GetProcAddress( dll, "GetRawInputData" );

	//CloseHandle( dll );

	if ( !GRRID || !RRID || !GRID ) {
		return FALSE;
	}

	raw_inited = TRUE;

	return TRUE;
}


/*
================
IN_ActivateRawMouse
================
*/
static void IN_ActivateRawMouse( void )
{
	RECT		window_rect;
	RAWINPUTDEVICE Rid;
	UINT num;
	int cnt;

	if ( raw_activated )
	{
		return; // already activated
	}

	num = 1;
	cnt = GRRID( &Rid, &num, sizeof( Rid ) );
	if ( cnt < 0 || !g_wv.hWnd )
	{
		Com_Printf( S_COLOR_YELLOW "Error getting registered raw input devices\n" );
		return; // error getting registered raw input devices
	}

	IN_UpdateWindow( &window_rect, qfalse );

	if ( cnt >= 1 && Rid.hwndTarget == g_wv.hWnd )
	{
		// device already exists?
	}
	else
	{
		Rid.usUsagePage = HID_USAGE_PAGE_GENERIC;
		Rid.usUsage = HID_USAGE_GENERIC_MOUSE;
		Rid.dwFlags = RIDEV_NOLEGACY /*| RIDEV_CAPTUREMOUSE*/; // skip all WM_*BUTTON* and WM_MOUSEMOVE stuff
		Rid.hwndTarget = g_wv.hWnd;

		if( !RRID( &Rid, 1, sizeof( Rid ) ) )
		{
			Com_Printf( S_COLOR_YELLOW "Error registering raw input device\n" );
			return;
		}
	}

	IN_CaptureMouse( &window_rect );

	raw_activated = TRUE;
}


/*
================
IN_DeactivateRawMouse
================
*/
static void IN_DeactivateRawMouse( void )
{
	if ( raw_activated )
	{
		RAWINPUTDEVICE Rid;

		Rid.usUsagePage = HID_USAGE_PAGE_GENERIC;
		Rid.usUsage = HID_USAGE_GENERIC_MOUSE;
		Rid.dwFlags = RIDEV_REMOVE;
		Rid.hwndTarget = NULL;
		if ( !RRID( &Rid, 1, sizeof( Rid ) ) )
		{
			Com_Printf( S_COLOR_YELLOW "Error removing raw input device\n" );
			return;
		}
	}

	raw_activated = FALSE;
}


/*
============================================================

DIRECT INPUT MOUSE CONTROL

============================================================
*/

#undef DEFINE_GUID

#define DEFINE_GUID(name, l, w1, w2, b1, b2, b3, b4, b5, b6, b7, b8) \
        const GUID name \
                = { l, w1, w2, { b1, b2,  b3,  b4,  b5,  b6,  b7,  b8 } }

DEFINE_GUID(GUID_SysMouse,   0x6F1D2B60,0xD5A0,0x11CF,0xBF,0xC7,0x44,0x45,0x53,0x54,0x00,0x00);
DEFINE_GUID(GUID_XAxis,   0xA36D02E0,0xC9F3,0x11CF,0xBF,0xC7,0x44,0x45,0x53,0x54,0x00,0x00);
DEFINE_GUID(GUID_YAxis,   0xA36D02E1,0xC9F3,0x11CF,0xBF,0xC7,0x44,0x45,0x53,0x54,0x00,0x00);
DEFINE_GUID(GUID_ZAxis,   0xA36D02E2,0xC9F3,0x11CF,0xBF,0xC7,0x44,0x45,0x53,0x54,0x00,0x00);


#define DINPUT_BUFFERSIZE           64
#define iDirectInputCreate(a,b,c,d)	pDirectInputCreate(a,b,c,d)

HRESULT (WINAPI *pDirectInputCreate)(HINSTANCE hinst, DWORD dwVersion,
	LPDIRECTINPUT * lplpDirectInput, LPUNKNOWN punkOuter);

static HINSTANCE hInstDI;

typedef struct MYDATA {
	LONG  lX;                   // X axis goes here
	LONG  lY;                   // Y axis goes here
	LONG  lZ;                   // Z axis goes here
	BYTE  bButtonA;             // One button goes here
	BYTE  bButtonB;             // Another button goes here
	BYTE  bButtonC;             // Another button goes here
	BYTE  bButtonD;             // Another button goes here
} MYDATA;

static DIOBJECTDATAFORMAT rgodf[] = {
  { &GUID_XAxis,    FIELD_OFFSET(MYDATA, lX),       DIDFT_AXIS | DIDFT_ANYINSTANCE,   0,},
  { &GUID_YAxis,    FIELD_OFFSET(MYDATA, lY),       DIDFT_AXIS | DIDFT_ANYINSTANCE,   0,},
  { &GUID_ZAxis,    FIELD_OFFSET(MYDATA, lZ),       0x80000000 | DIDFT_AXIS | DIDFT_ANYINSTANCE,   0,},
  { 0,              FIELD_OFFSET(MYDATA, bButtonA), DIDFT_BUTTON | DIDFT_ANYINSTANCE, 0,},
  { 0,              FIELD_OFFSET(MYDATA, bButtonB), DIDFT_BUTTON | DIDFT_ANYINSTANCE, 0,},
  { 0,              FIELD_OFFSET(MYDATA, bButtonC), 0x80000000 | DIDFT_BUTTON | DIDFT_ANYINSTANCE, 0,},
  { 0,              FIELD_OFFSET(MYDATA, bButtonD), 0x80000000 | DIDFT_BUTTON | DIDFT_ANYINSTANCE, 0,},
};

#define NUM_OBJECTS (sizeof(rgodf) / sizeof(rgodf[0]))

// NOTE TTimo: would be easier using c_dfDIMouse or c_dfDIMouse2
static DIDATAFORMAT	df = {
	sizeof(DIDATAFORMAT),       // this structure
	sizeof(DIOBJECTDATAFORMAT), // size of object data format
	DIDF_RELAXIS,               // absolute axis coordinates
	sizeof(MYDATA),             // device data size
	NUM_OBJECTS,                // number of objects
	rgodf,                      // and here they are
};

static LPDIRECTINPUT		g_pdi;
static LPDIRECTINPUTDEVICE	g_pMouse;

static void IN_DIMouse( int *mx, int *my );
static void IN_ShutdownDIMouse( void );

/*
========================
IN_InitDIMouse
========================
*/
static qboolean IN_InitDIMouse( void ) {
    HRESULT		hr;
	int			x, y;
	DIPROPDWORD	dipdw = {
		{
			sizeof(DIPROPDWORD),        // diph.dwSize
			sizeof(DIPROPHEADER),       // diph.dwHeaderSize
			0,                          // diph.dwObj
			DIPH_DEVICE,                // diph.dwHow
		},
		DINPUT_BUFFERSIZE,              // dwData
	};

	Com_DPrintf( "Initializing DirectInput...\n");

	if (!hInstDI) {
		hInstDI = LoadLibrary( TEXT( "dinput.dll" ) );

		if (hInstDI == NULL) {
			Com_DPrintf ("Couldn't load dinput.dll\n");
			return qfalse;
		}
	}

	if (!pDirectInputCreate) {
		pDirectInputCreate = (HRESULT (WINAPI *)(HINSTANCE, DWORD, LPDIRECTINPUT *, LPUNKNOWN))
			GetProcAddress(hInstDI,"DirectInputCreateA");

		if (!pDirectInputCreate) {
			Com_DPrintf ("Couldn't get DI proc addr\n");
			return qfalse;
		}
	}

	// register with DirectInput and get an IDirectInput to play with.
	hr = iDirectInputCreate( g_wv.hInstance, DIRECTINPUT_VERSION, &g_pdi, NULL);

	if (FAILED(hr)) {
		Com_DPrintf ("iDirectInputCreate failed\n");
		return qfalse;
	}

	// obtain an interface to the system mouse device.
	hr = IDirectInput_CreateDevice(g_pdi, &GUID_SysMouse, &g_pMouse, NULL);

	if (FAILED(hr)) {
		Com_DPrintf ("Couldn't open DI mouse device\n");
		IN_ShutdownDIMouse();
		return qfalse;
	}

	// set the data format to "mouse format".
	hr = IDirectInputDevice_SetDataFormat(g_pMouse, &df);

	if (FAILED(hr)) 	{
		Com_DPrintf ("Couldn't set DI mouse format\n");
		IN_ShutdownDIMouse();
		return qfalse;
	}

	// set the cooperativity level.
	hr = IDirectInputDevice_SetCooperativeLevel(g_pMouse, g_wv.hWnd,
			DISCL_EXCLUSIVE | DISCL_FOREGROUND);

	// https://zerowing.idsoftware.com/bugzilla/show_bug.cgi?id=50
	if (FAILED(hr)) {
		Com_DPrintf ("Couldn't set DI coop level\n");
		IN_ShutdownDIMouse();
		return qfalse;
	}


	// set the buffer size to DINPUT_BUFFERSIZE elements.
	// the buffer size is a DWORD property associated with the device
	{
		const GUID *guid = (const GUID *)(size_t)(1);
		hr = IDirectInputDevice_SetProperty( g_pMouse, guid, &dipdw.diph );
	}

	if (FAILED(hr)) {
		Com_DPrintf ("Couldn't set DI buffersize\n");
		IN_ShutdownDIMouse();
		return qfalse;
	}

	// clear any pending samples
	IN_DIMouse( &x, &y );
	IN_DIMouse( &x, &y );

	Com_DPrintf( "DirectInput initialized.\n");
	return qtrue;
}


/*
==========================
IN_ShutdownDIMouse
==========================
*/
static void IN_ShutdownDIMouse( void ) {
    if (g_pMouse) {
		IDirectInputDevice_Release(g_pMouse);
		g_pMouse = NULL;
	}

    if (g_pdi) {
		IDirectInput_Release(g_pdi);
		g_pdi = NULL;
	}
}


/*
==========================
IN_ActivateDIMouse
==========================
*/
static void IN_ActivateDIMouse( void ) {
	HRESULT		hr;

	if (!g_pMouse) {
		return;
	}

	// we may fail to reacquire if the window has been recreated
	hr = IDirectInputDevice_Acquire( g_pMouse );
	if (FAILED(hr)) {
		if ( !IN_InitDIMouse() ) {
			Com_Printf ("Falling back to Win32 mouse support...\n");
			Cvar_Set( "in_mouse", "-1" );
		}
	}
	while (ShowCursor (FALSE) >= 0)
		;
}


/*
==========================
IN_DeactivateDIMouse
==========================
*/
static void IN_DeactivateDIMouse( void ) {
	if (!g_pMouse) {
		return;
	}
	IDirectInputDevice_Unacquire( g_pMouse );
}


/*
===================
IN_DIMouse
===================
*/
static void IN_DIMouse( int *mx, int *my ) {
	DIDEVICEOBJECTDATA	od;
	DIMOUSESTATE		state;
	DWORD				dwElements;
	HRESULT				hr;
	int value;

	if ( !g_pMouse ) {
		return;
	}

	// fetch new events
	for (;;)
	{
		dwElements = 1;

		hr = IDirectInputDevice_GetDeviceData(g_pMouse,
				sizeof(DIDEVICEOBJECTDATA), &od, &dwElements, 0);
		if ((hr == DIERR_INPUTLOST) || (hr == DIERR_NOTACQUIRED)) {
			IDirectInputDevice_Acquire(g_pMouse);
			return;
		}

		/* Unable to read data or no data available */
		if ( FAILED(hr) ) {
			break;
		}

		if ( dwElements == 0 ) {
			break;
		}

		switch (od.dwOfs) {
		case DIMOFS_BUTTON0:
			if (od.dwData & 0x80)
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MOUSE1, qtrue, 0, NULL );
			else
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MOUSE1, qfalse, 0, NULL );
			break;

		case DIMOFS_BUTTON1:
			if (od.dwData & 0x80)
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MOUSE2, qtrue, 0, NULL );
			else
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MOUSE2, qfalse, 0, NULL );
			break;

		case DIMOFS_BUTTON2:
			if (od.dwData & 0x80)
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MOUSE3, qtrue, 0, NULL );
			else
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MOUSE3, qfalse, 0, NULL );
			break;

		case DIMOFS_BUTTON3:
			if (od.dwData & 0x80)
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MOUSE4, qtrue, 0, NULL );
			else
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MOUSE4, qfalse, 0, NULL );
			break;
		// https://zerowing.idsoftware.com/bugzilla/show_bug.cgi?id=50
		case DIMOFS_Z:
			value = od.dwData;
			if (value == 0) {

			} else if (value < 0) {
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MWHEELDOWN, qtrue, 0, NULL );
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MWHEELDOWN, qfalse, 0, NULL );
			} else {
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MWHEELUP, qtrue, 0, NULL );
				Sys_QueEvent( od.dwTimeStamp, SE_KEY, K_MWHEELUP, qfalse, 0, NULL );
			}
			break;
		}
	}

	// read the raw delta counter and ignore
	// the individual sample time / values
	hr = IDirectInputDevice_GetDeviceState(g_pMouse,
			sizeof(state), &state);
	if ( FAILED(hr) ) {
		*mx = *my = 0;
		return;
	}
	*mx = state.lX;
	*my = state.lY;
}

/*
============================================================

  MOUSE CONTROL

============================================================
*/

/*
===========
IN_ActivateMouse

Called when the window gains focus or changes in some way
===========
*/
static void IN_ActivateMouse( void )
{
	if ( !s_wmv.mouseInitialized )
		return;

	if ( !in_mouse->integer ) {
		s_wmv.mouseActive = qfalse;
		return;
	}

	if ( s_wmv.mouseActive )
		return;

	s_wmv.mouseActive = qtrue;

	if ( in_mouse->integer == -1 ) {
		IN_ActivateWin32Mouse();
	} else {
		if ( raw_inited )
			IN_ActivateRawMouse();
		else
			IN_ActivateDIMouse();
	}
}


/*
===========
IN_DeactivateMouse

Called when the window loses focus
===========
*/
static void IN_DeactivateMouse( void )
{
	if ( !s_wmv.mouseActive )
		return;

	if ( !s_wmv.mouseInitialized )
		return;

	s_wmv.oldButtonState = 0;
	s_wmv.mouseActive = qfalse;

	IN_DeactivateDIMouse();
	IN_DeactivateRawMouse();
	IN_DeactivateWin32Mouse();
}


/*
===========
IN_StartupMouse
===========
*/
static void IN_StartupMouse( void )
{
	s_wmv.mouseInitialized = qfalse;

	if ( in_mouse->integer == 0 ) {
		Com_DPrintf( "Mouse control not active.\n" );
		return;
	}

	if ( in_mouse->integer == -1 ) {
		Com_DPrintf( "Skipping check for Raw/DirectInput\n" );
	} else {

		if ( !g_wv.hWnd ) {
			Com_Error( ERR_FATAL, "No window for mouse init" );
		}

		if ( IN_InitRawMouse() ) {
			s_wmv.mouseInitialized = qtrue;
			Com_DPrintf( "Raw mouse input initialized.\n" );
			return;
		}

		if ( IN_InitDIMouse() ) {
			s_wmv.mouseInitialized = qtrue;
			return;
		}
		Com_DPrintf( "Falling back to Win32 mouse support...\n" );
	}

	s_wmv.mouseInitialized = qtrue;
}


/*
===========
IN_Win32MouseEvent
===========
*/
void IN_Win32MouseEvent( int mstate )
{

#define CHECK_BUTTON(button) \
	if ( mstate & (1<<(button-1)) ) { \
		if ( !(s_wmv.oldButtonState & (1<<(button-1))) ) \
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MOUSE##button, qtrue, 0, NULL ); \
	} else { \
		if 	( s_wmv.oldButtonState & (1<<(button-1)) ) \
			Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MOUSE##button, qfalse, 0, NULL ); \
	}

	// perform button actions
	CHECK_BUTTON(1);
	CHECK_BUTTON(2);
	CHECK_BUTTON(3);
	CHECK_BUTTON(4);
	CHECK_BUTTON(5);

#undef CHECK_BUTTON

	s_wmv.oldButtonState = mstate;
}


/*
===========
IN_RawMouseEvent
===========
*/
void IN_RawMouseEvent( LPARAM lParam )
{
	UINT err, dwSize;
	union {
		BYTE lpb[40];
		RAWINPUT raw;
	} u;

	dwSize = sizeof( u.raw );

	err = GRID( (HRAWINPUT) lParam, RID_INPUT, &u.raw, &dwSize, sizeof( RAWINPUTHEADER ) );
	if ( err == -1 )
		return;

	if ( u.raw.header.dwType != RIM_TYPEMOUSE || u.raw.data.mouse.usFlags != MOUSE_MOVE_RELATIVE )
		return;

	if ( u.raw.data.mouse.lLastX || u.raw.data.mouse.lLastY ) {
		Sys_QueEvent( g_wv.sysMsgTime, SE_MOUSE, u.raw.data.mouse.lLastX, u.raw.data.mouse.lLastY, 0, NULL );
	}

	if ( !u.raw.data.mouse.usButtonFlags )
		return;

#define CHECK_RAW_BUTTON(button) \
	if ( u.raw.data.mouse.usButtonFlags & RI_MOUSE_BUTTON_##button##_DOWN ) \
		Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MOUSE##button, qtrue, 0, NULL ); \
	if ( u.raw.data.mouse.usButtonFlags & RI_MOUSE_BUTTON_##button##_UP ) \
		Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MOUSE##button, qfalse, 0, NULL )

	CHECK_RAW_BUTTON(1);
	CHECK_RAW_BUTTON(2);
	CHECK_RAW_BUTTON(3);
	CHECK_RAW_BUTTON(4);
	CHECK_RAW_BUTTON(5);

#undef CHECK_RAW_BUTTON

	if ( u.raw.data.mouse.usButtonFlags & RI_MOUSE_WHEEL )
	{
		short data = u.raw.data.mouse.usButtonData;
		if ( data > 0 )
		{
			while( data > 0 )
			{
				Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELUP, qtrue, 0, NULL );
				Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELUP, qfalse, 0, NULL );
				data -= 120;
			}
		}
		else
		{
			while( data < 0 )
			{
				Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELDOWN, qtrue, 0, NULL );
				Sys_QueEvent( g_wv.sysMsgTime, SE_KEY, K_MWHEELDOWN, qfalse, 0, NULL );
				data += 120;
			}
		}
	}
}


/*
===========
IN_MouseMove
===========
*/
static void IN_MouseMove( void ) {
	int		mx = 0, my = 0;

	if ( g_pMouse ) {
		IN_DIMouse( &mx, &my );
	} else {
		if ( !raw_activated ) {
			IN_Win32Mouse( &mx, &my );
			// force the mouse to the center, so there's room to move
			if ( in_mouse->integer == -1 ) {
				SetCursorPos( window_center.x, window_center.y );
			}
		}
	}

	if ( !mx && !my ) {
		return;
	}

	Sys_QueEvent( 0, SE_MOUSE, mx, my, 0, NULL );
}


/*
	in_minimize processing
*/

extern int HotKey;
extern void Win_RemoveHotkey( void );
extern void Win_AddHotkey( void );

extern int Win32_GetKey( const char **s, char *buf, int buflen );

/*
=========================================================================

=========================================================================
*/
static void IN_GetHotkey( cvar_t *var, int *pHotKey ) {

	char	kset[256], buf[64];
	const char *s;
	int		i, code;

	if ( !pHotKey )
		return;

	*pHotKey = 0;

	if ( !var )
		return;

	s = var->string;

	if ( !s ) {
		Win_RemoveHotkey();
		return;
	}

	memset( kset, 0, sizeof( kset ) );

	for ( i = 0; i < 4; i++ )
	{
		code = Win32_GetKey( &s, buf, sizeof( buf ) );
		if ( code == 0 ) // no more tokens
			break;
		if ( code < 0 || kset[code & 0xFF ] ||
			(	code != VK_CONTROL && code != VK_LCONTROL && code != VK_RCONTROL
				&& code != VK_MENU && code != VK_LMENU && code != VK_RMENU
				&& code != VK_SHIFT && code != VK_LSHIFT && code != VK_RSHIFT
				&& code != (VK_LWIN|HK_MOD_LWIN) && code != (VK_RWIN|HK_MOD_RWIN)
				&& *pHotKey & 0xFF )) {
			Com_Printf( "%s:"S_COLOR_YELLOW" invalid token %s\n", var->name, buf );
			*pHotKey = 0;
			break;
		}
		kset[code & 0xFF] = 1;
		switch ( code ) {
			case VK_MENU:	 *pHotKey |= HK_MOD_ALT; break;
			case VK_LMENU:	 *pHotKey |= (HK_MOD_ALT|HK_MOD_LALT); break;
			case VK_RMENU:	 *pHotKey |= (HK_MOD_ALT|HK_MOD_RALT); break;
			case VK_CONTROL: *pHotKey |= HK_MOD_CONTROL; break;
			case VK_LCONTROL:*pHotKey |= (HK_MOD_CONTROL|HK_MOD_LCONTROL); break;
			case VK_RCONTROL:*pHotKey |= (HK_MOD_CONTROL|HK_MOD_RCONTROL); break;
			case VK_SHIFT:	 *pHotKey |= HK_MOD_SHIFT; break;
			case VK_LSHIFT:	 *pHotKey |= HK_MOD_SHIFT|HK_MOD_LSHIFT; break;
			case VK_RSHIFT:	 *pHotKey |= HK_MOD_SHIFT|HK_MOD_RSHIFT; break;
			case VK_LWIN:	 *pHotKey |= HK_MOD_WIN; break;
			case (VK_LWIN|HK_MOD_LWIN): *pHotKey |= (HK_MOD_WIN|HK_MOD_LWIN); break;
			case (VK_RWIN|HK_MOD_RWIN): *pHotKey |= (HK_MOD_WIN|HK_MOD_RWIN); break;
			default:		 *pHotKey |= (code & 0xFF); break;
		};
    }

	if ( i == 0 )
	{
		Win_RemoveHotkey();
		return;
	}

	if ( *pHotKey == VK_OEM_3 // '~'
			|| *pHotKey == VK_RETURN
			|| *pHotKey == HK_MOD_WIN
			|| *pHotKey == (HK_MOD_WIN|HK_MOD_LWIN)
			|| *pHotKey == (HK_MOD_WIN|HK_MOD_RWIN)
			|| *pHotKey == (VK_RETURN|HK_MOD_ALT)
			|| *pHotKey == (HK_MOD_CONTROL|VK_PAUSE)) {
		Com_Printf( "%s:"S_COLOR_YELLOW" invalid hotkey %s\n", var->name, var->string );
		*pHotKey = 0;
	}

	//Com_Printf("GetHotkey: %06X\n",*HotKey);
	Win_RemoveHotkey();
	Win_AddHotkey();
}


/*
===========
IN_Minimize
===========
*/
static void IN_Minimize( void )
{
	if ( !CL_VideoRecording() || ( re.CanMinimize && re.CanMinimize() ) )
		WIN_Minimize();
}


/*
===========
IN_Startup
===========
*/
void IN_Startup( void ) {
	Com_DPrintf( "\n------- Input Initialization -------\n" );
	IN_StartupMouse();
	Com_DPrintf( "------------------------------------\n" );

	in_mouse->modified = qfalse;
}


/*
===========
IN_Shutdown
===========
*/
void IN_Shutdown( void ) {
	IN_DeactivateMouse();
	IN_ShutdownDIMouse();
	Cmd_RemoveCommand( "minimize" );
	Cmd_RemoveCommand( "in_restart" );
}


/*
===========
IN_Init
===========
*/
void IN_Restart_f( void );

void IN_Init( void ) {

	// mouse variables
	in_mouse = Cvar_Get ("in_mouse", "1", CVAR_ARCHIVE |CVAR_LATCH );
	Cvar_CheckRange( in_mouse, "-1", "1", CV_INTEGER );
	Cvar_SetDescription( in_mouse,
		"Mouse data input source:\n" \
		"  0 - disable mouse input\n" \
		"  1 - di/raw mouse\n" \
		" -1 - win32 mouse" );

	in_nograb = Cvar_Get( "in_nograb", "0", 0 );
	Cvar_SetDescription( in_nograb, "Do not capture mouse in game, may be useful during online streaming." );

	in_logitechbug = Cvar_Get( "in_logitechbug", "0", CVAR_ARCHIVE_ND );
	Cvar_SetDescription( in_logitechbug, "Toggle the use of special code in the game that addresses a bug in the logitech mouse driver software." );

	in_minimize	= Cvar_Get( "in_minimize", "", CVAR_ARCHIVE | CVAR_LATCH );
	Cvar_SetDescription( in_minimize, "Hotkey for minimize/restore main window." );

	Cmd_AddCommand( "minimize", IN_Minimize );
	Cmd_AddCommand( "in_restart", IN_Restart_f );

	IN_GetHotkey( in_minimize, &HotKey );

	IN_Startup();
}


/*
===========
IN_Activate

Called when the main window gains or loses focus.
The window may have been destroyed and recreated
between a deactivate and an activate.
===========
*/
void IN_Activate( qboolean active ) {

	if ( !active ) {
		IN_DeactivateMouse();
	}
}


/*
==================
IN_Frame

Called every frame, even if not generating commands
==================
*/
void IN_Frame( void ) {
	if ( !s_wmv.mouseInitialized ) {
		return;
	}

	if ( Key_GetCatcher() & KEYCATCH_CONSOLE ) {
		// temporarily deactivate if not in the game and
		// running on the desktop with multimonitor configuration
		if ( !glw_state.cdsFullscreen || glw_state.monitorCount > 1 ) {
			IN_DeactivateMouse();
			//WIN_EnableAltTab();
			//WIN_DisableHook();
			return;
		}
	}

	if ( !gw_active || gw_minimized || in_nograb->integer ) {
		IN_DeactivateMouse();
		return;
	}

	IN_ActivateMouse();

	//WIN_DisableAltTab();
	WIN_EnableHook();

	// post events to the system que
	IN_MouseMove();
}


/*
=================
In_Restart_f

Restart the input subsystem
=================
*/
void IN_Restart_f( void ) {
	IN_Shutdown();
	IN_Init();
}


