#pragma once
#include "Settings.h"
#include "wx/wx.h" 
#include <wx/spinctrl.h>
#include <wx/clrpicker.h>
class Configuartion : public wxDialog
{
public:

	Configuartion(wxWindow* parent, Settings* custom);

private:
	Settings* customSettings;
	wxBoxSizer* mainSize;
	wxSpinCtrl* SizeSpin;
	wxColourPickerCtrl* livingCellNewColor;

	void OnSpin(wxSpinEvent& event);
	void ColourPicker(wxColourPickerEvent& color);
	void Button(wxCommandEvent& command);

	wxDECLARE_EVENT_TABLE();
};

