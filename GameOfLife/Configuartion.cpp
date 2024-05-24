#include "Configuartion.h"
#include <wx/sizer.h>
#include <wx/button.h>

wxBEGIN_EVENT_TABLE(Configuartion,wxDialog)
EVT_SPIN(wxID_ANY,Configuartion::OnSpin)
EVT_COLOURPICKER_CHANGED(wxID_ANY,Configuartion::ColourPicker)
EVT_BUTTON(wxID_OK, Configuartion::Button)
EVT_BUTTON(wxID_CANCEL, Configuartion::Button)
END_EVENT_TABLE()



Configuartion::Configuartion(wxWindow* parent, Settings* custom) : wxDialog(parent, wxID_ANY, " Game of Life Settings ", wxDefaultPosition, wxDefaultSize)
{
	customSettings = custom;
	mainSize = new wxBoxSizer(wxVERTICAL);
	SetSizer(mainSize);
	wxBoxSizer* Sizer = new wxBoxSizer(wxHORIZONTAL);
	Sizer->Add(new wxStaticText(this, wxID_ANY, " Grid Size: "), 0, wxLEFT | wxRIGHT, 5);
	SizeSpin = new wxSpinCtrl(this, wxID_ANY, wxString::Format("%d", customSettings->gridSize), wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 1, 100, customSettings->gridSize);
	Sizer->Add(SizeSpin, 1, wxLEFT | wxRIGHT, 5);
	mainSize->Add(Sizer, 0, wxALL | wxEXPAND, 5);

	

}

void Configuartion::OnSpin(wxSpinEvent& event)
{
	customSettings->gridSize = event.GetInt();
}

void Configuartion::ColourPicker(wxColourPickerEvent& color)
{
	customSettings->livingCellColour[0] = color.GetColour().Red();
	customSettings->livingCellColour[1] = color.GetColour().Green();
	customSettings->livingCellColour[2] = color.GetColour().Blue();
	customSettings->livingCellColour[3] = color.GetColour().Alpha();
}

void Configuartion::Button(wxCommandEvent& command)
{
	if (command.GetId() == wxID_OK)
	{
		customSettings->gridSize = SizeSpin->GetValue();
		customSettings->livingCellColour[0] = livingCellNewColor->GetColour().Red();
		customSettings->livingCellColour[1] = livingCellNewColor->GetColour().Green();
		customSettings->livingCellColour[2] = livingCellNewColor->GetColour().Blue();
		customSettings->livingCellColour[3] = livingCellNewColor->GetColour().Alpha();
	}

	EndModal(command.GetId());
}
