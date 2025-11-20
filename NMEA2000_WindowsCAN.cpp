/*
NMEA2000_WindowsCAN.cpp

Initial implementation for Windows CAN support using CANalyst-II DLL.
Based on NMEA2000_SocketCAN.cpp

*/

#include "NMEA2000_WindowsCAN.h"
#include <iostream>
#include <cstring>

// CANalyst-II structures (from ControlCAN.h)
typedef struct _VCI_CAN_OBJ {
    UINT ID;
    UINT TimeStamp;
    BYTE TimeFlag;
    BYTE SendType;
    BYTE RemoteFlag;
    BYTE ExternFlag;
    BYTE DataLen;
    BYTE Data[8];
    BYTE Reserved[3];
} VCI_CAN_OBJ, *PVCI_CAN_OBJ;

typedef struct _VCI_INIT_CONFIG {
    DWORD AccCode;
    DWORD AccMask;
    DWORD Reserved;
    UCHAR Filter;
    UCHAR Timing0;
    UCHAR Timing1;
    UCHAR Mode;
} VCI_INIT_CONFIG, *PVCI_INIT_CONFIG;

const DWORD STATUS_OK = 1;

// Constructor
tNMEA2000_WindowsCAN::tNMEA2000_WindowsCAN(DWORD devType, DWORD devIdx, DWORD canIdx) : tNMEA2000()
{
    deviceType = devType;
    deviceIndex = devIdx;
    canIndex = canIdx;

    hDLL = LoadLibraryA("ControlCAN.dll");
    if (hDLL == NULL) {
        std::cerr << "Failed to load ControlCAN.dll" << std::endl;
        return;
    }

    VCI_OpenDevice = (VCI_OpenDevice_t)GetProcAddress(hDLL, "VCI_OpenDevice");
    VCI_CloseDevice = (VCI_CloseDevice_t)GetProcAddress(hDLL, "VCI_CloseDevice");
    VCI_InitCAN = (VCI_InitCAN_t)GetProcAddress(hDLL, "VCI_InitCAN");
    VCI_StartCAN = (VCI_StartCAN_t)GetProcAddress(hDLL, "VCI_StartCAN");
    VCI_ResetCAN = (VCI_ResetCAN_t)GetProcAddress(hDLL, "VCI_ResetCAN");
    VCI_Transmit = (VCI_Transmit_t)GetProcAddress(hDLL, "VCI_Transmit");
    VCI_Receive = (VCI_Receive_t)GetProcAddress(hDLL, "VCI_Receive");

    if (!VCI_OpenDevice || !VCI_InitCAN || !VCI_StartCAN || !VCI_Transmit || !VCI_Receive) {
        std::cerr << "Failed to get function pointers from ControlCAN.dll" << std::endl;
    }
}

// Destructor
tNMEA2000_WindowsCAN::~tNMEA2000_WindowsCAN()
{
    if (VCI_ResetCAN) VCI_ResetCAN(deviceType, deviceIndex, canIndex);
    if (VCI_CloseDevice) VCI_CloseDevice(deviceType, deviceIndex);
    if (hDLL) FreeLibrary(hDLL);
}

// CANOpen
bool tNMEA2000_WindowsCAN::CANOpen()
{
    if (!VCI_OpenDevice) return false;

    DWORD ret = VCI_OpenDevice(deviceType, deviceIndex, 0);
    if (ret != STATUS_OK) {
        std::cerr << "Failed to open CAN device: " << ret << std::endl;
        return false;
    }

    // Init CAN for 250kbps (NMEA2000)
    VCI_INIT_CONFIG config;
    config.AccCode = 0;
    config.AccMask = 0xFFFFFFFF;
    config.Filter = 1;
    config.Timing0 = 0x01;  // For 250kbps
    config.Timing1 = 0x1C;
    config.Mode = 0;

    ret = VCI_InitCAN(deviceType, deviceIndex, canIndex, &config);
    if (ret != STATUS_OK) {
        std::cerr << "Failed to init CAN: " << ret << std::endl;
        return false;
    }

    ret = VCI_StartCAN(deviceType, deviceIndex, canIndex);
    if (ret != STATUS_OK) {
        std::cerr << "Failed to start CAN: " << ret << std::endl;
        return false;
    }

    return true;
}

// CANSendFrame
bool tNMEA2000_WindowsCAN::CANSendFrame(unsigned long id, unsigned char len, const unsigned char *buf, bool wait_sent)
{
    (void)wait_sent;

    VCI_CAN_OBJ frame;
    memset(&frame, 0, sizeof(frame));
    frame.ID = id;
    frame.ExternFlag = 1;  // Extended frame
    frame.DataLen = len;
    memcpy(frame.Data, buf, len);

    DWORD ret = VCI_Transmit(deviceType, deviceIndex, canIndex, &frame, 1);
    return (ret == 1);
}

// CANGetFrame
bool tNMEA2000_WindowsCAN::CANGetFrame(unsigned long &id, unsigned char &len, unsigned char *buf)
{
    VCI_CAN_OBJ frame;
    DWORD ret = VCI_Receive(deviceType, deviceIndex, canIndex, &frame, 1, 0);
    if (ret == 1) {
        id = frame.ID;
        len = frame.DataLen;
        memcpy(buf, frame.Data, len);
        return true;
    }
    return false;
}