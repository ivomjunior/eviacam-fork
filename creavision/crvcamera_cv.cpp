/////////////////////////////////////////////////////////////////////////////
// Copyright:   (C) 2008-19 Cesar Mauri Loba - CREA Software Systems
// 
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/>.
/////////////////////////////////////////////////////////////////////////////
#include "crvcamera_cv.h"
#include <opencv2/core/mat.hpp>
#include <opencv2/videoio.hpp>
#include <sys/timeb.h>
#include <sys/types.h>
#include <stdio.h>
#include <cassert>

bool CCameraCV::g_cvInitialized= false;
int CCameraCV::g_numDevices= 0;
char CCameraCV::g_deviceNames[MAX_CV_DEVICES][50];

#if defined(WIN32)
#include <windows.h>
#include <dshow.h>
#include <olectl.h>
#include <wchar.h>

#define MAX_KEY_LENGTH 255
#define MAX_VALUE_NAME 16383

// Workround to enable capture at 30fps for some camera models
// Should be called with administrative rights
// Return 0 if ok, -1 if permission denied
int VfwCamFpsWorkaround ()
{
	HKEY hKey;    
	TCHAR    achKey[MAX_KEY_LENGTH];   // buffer for subkey name
    DWORD    cbName;                   // size of name string 
    TCHAR    achClass[MAX_PATH] = TEXT("");  // buffer for class name 
    DWORD    cchClassName = MAX_PATH;  // size of class string 
    DWORD    cSubKeys=0;               // number of subkeys 
    DWORD    cbMaxSubKey;              // longest subkey size 
    DWORD    cchMaxClass;              // longest class string 
    DWORD    cValues;              // number of values for key 
    DWORD    cchMaxValue;          // longest value name 
    DWORD    cbMaxValueData;       // longest value data 
    DWORD    cbSecurityDescriptor; // size of security descriptor 
    FILETIME ftLastWriteTime;      // last write time 
	DWORD i, retCode;   
   // DWORD cchValue = MAX_VALUE_NAME; 

	// Open key
	retCode= RegOpenKeyEx(HKEY_LOCAL_MACHINE, TEXT("SOFTWARE\\Microsoft\\VfWWDM Mapper"), 
							0, KEY_ALL_ACCESS, &hKey);
	if (retCode!= ERROR_SUCCESS) return -1;

	// Get the class name and the value count. 
    retCode = RegQueryInfoKey(
        hKey,                    // key handle 
        achClass,                // buffer for class name 
        &cchClassName,           // size of class string 
        NULL,                    // reserved 
        &cSubKeys,               // number of subkeys 
        &cbMaxSubKey,            // longest subkey size 
        &cchMaxClass,            // longest class string 
        &cValues,                // number of values for this key 
        &cchMaxValue,            // longest value name 
        &cbMaxValueData,         // longest value data 
        &cbSecurityDescriptor,   // security descriptor 
        &ftLastWriteTime);       // last write time 
 
	// Enumerate the subkeys
	if (cSubKeys) {
		for (i=0; i<cSubKeys; i++) { 
			cbName = MAX_KEY_LENGTH;
			retCode = RegEnumKeyEx(hKey, i,	achKey, &cbName, NULL, 
									NULL, NULL, &ftLastWriteTime); 

			if (retCode == ERROR_SUCCESS) {
				HKEY hKeyValue;

				retCode= RegOpenKeyEx(hKey, achKey, 0, KEY_WRITE, &hKeyValue);
				if (retCode== ERROR_SUCCESS) {
					DWORD value= 333330;
					retCode= RegSetValueEx(hKeyValue, TEXT("AvgTimePerFrame"), 0, REG_DWORD, 
											(const BYTE *) &value, sizeof(DWORD));
				}
				RegCloseKey(hKeyValue);
			}
		}
	} 

	// Close key
	RegCloseKey(hKey);

	return 0;
}

#endif

CCameraCV::CCameraCV(int cameraId, unsigned int width, int unsigned height, float fr)
{
	if (cameraId>= GetNumDevices()) throw camera_exception("wrong camera id");
	m_Id= cameraId;
	m_Width= width;
	m_Height= height;
	m_FrameRate= fr;
	m_pCvCapture = new cv::VideoCapture();

#if defined(WIN32)
	VfwCamFpsWorkaround ();
#endif
}

CCameraCV::~CCameraCV(void)
{
	Close ();	
	delete m_pCvCapture;
	m_pCvCapture = nullptr;
}

bool CCameraCV::DoOpen ()
{
	if (m_pCvCapture->isOpened()) return true;	// Already opened
	m_pCvCapture->open(m_Id);
	if (!m_pCvCapture->isOpened()) return false;
	
	// Try to set capture parameters although not always works
	m_pCvCapture->set(cv::CAP_PROP_FRAME_WIDTH, static_cast<double>(m_Width));
	m_pCvCapture->set(cv::CAP_PROP_FRAME_HEIGHT, static_cast<double>(m_Height));
	// The following line does nothing under MS Windows
	//m_pCvCapture->set(cv::CAP_PROP_FPS, static_cast<double>(m_FrameRate));

	return true;
}

void CCameraCV::DoClose ()
{
	m_pCvCapture->release();
}

bool CCameraCV::DoQueryFrame(cv::Mat& frame)
{
	assert (m_pCvCapture->isOpened());
	if (!m_pCvCapture->isOpened()) return false; // FIXME(silhusk): could remove this check?

	if (!m_pCvCapture->read(frame)) {
		return false;
	};
	
#if defined(linux)
	// FIXME(silhusk): reimplement for `frame` instead of `pImage`
	// It seems that under Linux no proper channelSeq is reported
	// Tested with Logitech Quickcam pro 4000 
	pImage->channelSeq[0]= 'B';
	pImage->channelSeq[2]= 'R';
#endif

	return true;
}

int CCameraCV::GetNumDevices()
{
	if (!g_cvInitialized) {		
		g_cvInitialized= true; 

		int i;
		cv::VideoCapture tmpCapture;

		// Detect number of connected devices
		for (i= 0; i< MAX_CV_DEVICES; ++i) {
			if (!tmpCapture.open(i)) break;

			tmpCapture.release();

			// Generate device name
			sprintf (g_deviceNames[i], "Camera (Id:%d)", i);
		}		
		g_numDevices= i;
	}
	return g_numDevices;
}

char* CCameraCV::GetDeviceName (unsigned int id)
{
	if ((int) id>= GetNumDevices()) return NULL;	
	return g_deviceNames[id];
}

#if defined(WIN32)
void CCameraCV::ShowSettingsDialog()
{
	bool shown = false;

	HRESULT hrCo = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	const bool shouldUninit = SUCCEEDED(hrCo);

	ICreateDevEnum* pSysDevEnum = NULL;
	IEnumMoniker* pEnumCat = NULL;
	IBaseFilter* pFilter = NULL;
	WCHAR friendlyName[256] = L"Camera Settings";

	HRESULT hr = CoCreateInstance(
		CLSID_SystemDeviceEnum,
		NULL,
		CLSCTX_INPROC_SERVER,
		IID_ICreateDevEnum,
		reinterpret_cast<void**>(&pSysDevEnum));

	if (SUCCEEDED(hr) && pSysDevEnum != NULL) {
		hr = pSysDevEnum->CreateClassEnumerator(CLSID_VideoInputDeviceCategory, &pEnumCat, 0);
		if (hr == S_OK && pEnumCat != NULL) {
			IMoniker* pMoniker = NULL;
			ULONG cFetched = 0;
			int deviceCounter = 0;

			while (pEnumCat->Next(1, &pMoniker, &cFetched) == S_OK) {
				IPropertyBag* pPropBag = NULL;
				hr = pMoniker->BindToStorage(0, 0, IID_IPropertyBag, reinterpret_cast<void**>(&pPropBag));
				if (FAILED(hr) || pPropBag == NULL) {
					pMoniker->Release();
					continue;
				}

				if (deviceCounter == m_Id) {
					VARIANT varName;
					VariantInit(&varName);
					hr = pPropBag->Read(L"FriendlyName", &varName, 0);
					if (FAILED(hr)) {
						hr = pPropBag->Read(L"Description", &varName, 0);
					}
					if (SUCCEEDED(hr) && varName.vt == VT_BSTR && varName.bstrVal != NULL) {
						wcsncpy(friendlyName, varName.bstrVal, 255);
						friendlyName[255] = L'\0';
					}
					VariantClear(&varName);

					pPropBag->Release();
					pMoniker->BindToObject(NULL, NULL, IID_IBaseFilter, reinterpret_cast<void**>(&pFilter));
					pMoniker->Release();
					break;
				}

				pPropBag->Release();
				pMoniker->Release();
				deviceCounter++;
			}

			pEnumCat->Release();
		}

		pSysDevEnum->Release();
	}

	if (pFilter != NULL) {
		ISpecifyPropertyPages* pProp = NULL;
		hr = pFilter->QueryInterface(IID_ISpecifyPropertyPages, reinterpret_cast<void**>(&pProp));
		if (SUCCEEDED(hr) && pProp != NULL) {
			FILTER_INFO filterInfo;
			ZeroMemory(&filterInfo, sizeof(filterInfo));
			pFilter->QueryFilterInfo(&filterInfo);

			IUnknown* pFilterUnk = NULL;
			pFilter->QueryInterface(IID_IUnknown, reinterpret_cast<void**>(&pFilterUnk));

			CAUUID caGUID = { 0, NULL };
			hr = pProp->GetPages(&caGUID);
			if (SUCCEEDED(hr) && caGUID.cElems > 0 && caGUID.pElems != NULL && pFilterUnk != NULL) {
				const WCHAR* caption = (filterInfo.achName[0] != 0) ? filterInfo.achName : friendlyName;
				HRESULT hrFrame = OleCreatePropertyFrame(
					GetActiveWindow(),
					0, 0,
					caption,
					1,
					&pFilterUnk,
					caGUID.cElems,
					caGUID.pElems,
					0,
					0,
					NULL);
				if (SUCCEEDED(hrFrame)) {
					shown = true;
				}
			}

			if (caGUID.pElems != NULL) CoTaskMemFree(caGUID.pElems);
			if (pFilterUnk != NULL) pFilterUnk->Release();
			if (filterInfo.pGraph != NULL) filterInfo.pGraph->Release();
			pProp->Release();
		}

		pFilter->Release();
	}

	if (shouldUninit) {
		CoUninitialize();
	}

	if (!shown) {
		MessageBoxW(
			GetActiveWindow(),
			L"O driver desta c\u00e2mera n\u00e3o disponibiliza uma janela de configura\u00e7\u00f5es.",
			L"Enable Viacam",
			MB_OK | MB_ICONINFORMATION);
	}
}
#endif
