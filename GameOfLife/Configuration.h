#pragma once
#include "wx/wx.h" 
#include <wx/spinctrl.h>
#include <wx/clrpicker.h>
#include "Settings.h"
class Configuration : public wxDialog
{
public:

	Configuration(wxWindow* parent,Settings& customPanel);

private:
	Settings& customPanelRef;
	wxSpinCtrl* SizeSpin = nullptr;
	wxSpinCtrl* TimeSpin = nullptr;
	wxColourPickerCtrl* livingCellNewColor = nullptr;
	wxColourPickerCtrl* deadCellColor = nullptr;
	wxColourPickerCtrl* GridColor = nullptr;
	wxColourPickerCtrl* TenGridColor = nullptr;
	wxWindow* pParent = nullptr;

	void OKButton(wxCommandEvent& command);
	void CancelButton(wxCommandEvent& command);

	wxDECLARE_EVENT_TABLE();
};

