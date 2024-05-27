#include "Configuration.h"


wxBEGIN_EVENT_TABLE(Configuration,wxDialog)
EVT_BUTTON(wxID_OK, Configuration::OKButton)
EVT_BUTTON(wxID_CANCEL, Configuration::CancelButton)
END_EVENT_TABLE()



Configuration::Configuration(wxWindow* parent, Settings& customPanel) : wxDialog(parent, wxID_ANY, " Settings ", wxPoint(100, 100), wxSize(200, 200)), customPanelRef(customPanel)
{
	wxBoxSizer* mainSizer = new wxBoxSizer (wxVERTICAL);
	SetSizer(mainSizer);
	wxBoxSizer* Spinsizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* Colorsizer = new wxBoxSizer(wxHORIZONTAL);

	SizeSpin = new wxSpinCtrl(this, wxID_ANY);
    livingCellNewColor = new wxColourPickerCtrl(this, wxID_ANY);

	wxStaticText* SizeSpinLabel = new wxStaticText(this, wxID_ANY, " Grid Size: ");
	SizeSpinLabel->SetMinSize(wxSize(75, 50));
	wxStaticText* SizeColorLabel = new wxStaticText(this, wxID_ANY, " Colour: ");
	SizeColorLabel->SetMinSize(wxSize(75,50));

	Spinsizer->Add(SizeSpinLabel);
	Spinsizer->Add(SizeSpin);
	Colorsizer->Add(SizeColorLabel);
	Colorsizer->Add(livingCellNewColor);
	mainSizer->AddSpacer(10);
	mainSizer->Add(Spinsizer);
	mainSizer->Add(Colorsizer);

	wxSizer* buttons = CreateButtonSizer(wxOK | wxCANCEL);
	mainSizer->Add(buttons);
	
}

void Configuration::OKButton(wxCommandEvent& command)
{
	
	customPanelRef.SetGridSize(SizeSpin->GetValue());
	customPanelRef.SetLivingColor(livingCellNewColor->GetColour());

	EndModal(wxID_OK);

}

void Configuration::CancelButton(wxCommandEvent& command)
{
	EndModal(wxID_CANCEL);
}
