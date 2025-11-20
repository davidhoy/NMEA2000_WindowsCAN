/*
NMEA2000_WindowsCAN.h

Initial implementation for Windows CAN support using CANalyst-II DLL.
Based on NMEA2000_SocketCAN.h

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to use,
copy, modify, merge, publish, distribute, sublicense, and/or sell copies of the
Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

Inherited NMEA2000 object for Windows CAN setup using CANalyst-II.
*/

#ifndef NMEA2000_WINDOWSCAN_H_
#define NMEA2000_WINDOWSCAN_H_

#include <NMEA2000.h>
#include <N2kMsg.h>
#include <windows.h>

// CANalyst-II DLL function pointers
typedef DWORD (__stdcall *VCI_OpenDevice_t)(DWORD, DWORD, DWORD);
typedef DWORD (__stdcall *VCI_CloseDevice_t)(DWORD, DWORD);
typedef DWORD (__stdcall *VCI_InitCAN_t)(DWORD, DWORD, DWORD, PVCI_INIT_CONFIG);
typedef DWORD (__stdcall *VCI_StartCAN_t)(DWORD, DWORD, DWORD);
typedef DWORD (__stdcall *VCI_ResetCAN_t)(DWORD, DWORD, DWORD);
typedef DWORD (__stdcall *VCI_Transmit_t)(DWORD, DWORD, DWORD, PVCI_CAN_OBJ, ULONG);
typedef ULONG (__stdcall *VCI_Receive_t)(DWORD, DWORD, DWORD, PVCI_CAN_OBJ, ULONG, INT);

//-----------------------------------------------------------------------------
class tNMEA2000_WindowsCAN : public tNMEA2000
{
protected:
    bool CANSendFrame(unsigned long id, unsigned char len, const unsigned char *buf, bool wait_sent) override;
    bool CANOpen() override;
    bool CANGetFrame(unsigned long &id, unsigned char &len, unsigned char *buf) override;

    HINSTANCE hDLL;
    VCI_OpenDevice_t VCI_OpenDevice;
    VCI_CloseDevice_t VCI_CloseDevice;
    VCI_InitCAN_t VCI_InitCAN;
    VCI_StartCAN_t VCI_StartCAN;
    VCI_ResetCAN_t VCI_ResetCAN;
    VCI_Transmit_t VCI_Transmit;
    VCI_Receive_t VCI_Receive;

    DWORD deviceType;  // e.g., 4 for USBCAN-2A
    DWORD deviceIndex; // e.g., 0
    DWORD canIndex;    // e.g., 0

public:
    tNMEA2000_WindowsCAN(DWORD devType = 4, DWORD devIdx = 0, DWORD canIdx = 0);
    virtual ~tNMEA2000_WindowsCAN();
};

#endif /* NMEA2000_WINDOWSCAN_H_ */