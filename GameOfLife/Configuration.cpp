#include "Configuration.h"


wxBEGIN_EVENT_TABLE(Configuration,wxDialog)
EVT_BUTTON(wxID_OK, Configuration::OKButton)
EVT_BUTTON(wxID_CANCEL, Configuration::CancelButton)
END_EVENT_TABLE()



Configuration::Configuration(wxWindow* parent, Settings& customPanel) : wxDialog(parent, wxID_ANY, " Settings ", wxPoint(100, 100), wxSize(200, 200)), pParent(parent),customPanelRef(customPanel)
{
	wxBoxSizer* mainSizer = new wxBoxSizer (wxVERTICAL);
	SetSizer(mainSizer);
	wxBoxSizer* Spinsizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* Colorsizer = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* Spinsizer1 = new wxBoxSizer(wxHORIZONTAL);
	wxBoxSizer* Colorsizer1 = new wxBoxSizer(wxHORIZONTAL);

	SizeSpin = new wxSpinCtrl(this, wxID_ANY);
	TimeSpin = new wxSpinCtrl(this, wxID_ANY);
    livingCellNewColor = new wxColourPickerCtrl(this, wxID_ANY);
	deadCellColor = new wxColourPickerCtrl(this, wxID_ANY);

	wxStaticText* SizeSpinLabel = new wxStaticText(this, wxID_ANY, " Grid Size: ");
	SizeSpinLabel->SetMinSize(wxSize(55, 30));
	wxStaticText* SizeColorLabel = new wxStaticText(this, wxID_ANY, " Live Cell: ");
	SizeColorLabel->SetMinSize(wxSize(55, 30));
	wxStaticText* TimeSpinLabel = new wxStaticText(this, wxID_ANY, " Interval ");
	TimeSpinLabel->SetMinSize(wxSize(55, 30));
	wxStaticText* SizeColorDeadLabel = new wxStaticText(this, wxID_ANY, " Dead Cell: ");
	SizeColorDeadLabel->SetMinSize(wxSize(55, 30));

	Spinsizer->Add(SizeSpinLabel);
	Spinsizer->Add(SizeSpin);
	Spinsizer1->Add(TimeSpinLabel);
	Spinsizer1->Add(TimeSpin);
	Colorsizer->Add(SizeColorLabel);
	Colorsizer->Add(livingCellNewColor);
	Colorsizer1->Add(SizeColorDeadLabel);
	Colorsizer1->Add(deadCellColor);
	mainSizer->AddSpacer(10);
	mainSizer->Add(Spinsizer);
	mainSizer->Add(Spinsizer1);
	mainSizer->Add(Colorsizer);
	mainSizer->Add(Colorsizer1);

	wxSizer* buttons = CreateButtonSizer(wxOK | wxCANCEL);
	mainSizer->Add(buttons);
	
}

void Configuration::OKButton(wxCommandEvent& command)
{
	
	customPanelRef.SetGridSize(SizeSpin->GetValue());
	customPanelRef.SetTime(TimeSpin->GetValue());
	customPanelRef.SetLivingColor(livingCellNewColor->GetColour());
	customPanelRef.SetdeadCellcolour(deadCellColor->GetColour());

	EndModal(wxID_OK);

}

void Configuration::CancelButton(wxCommandEvent& command)
{
	EndModal(wxID_CANCEL);
}
