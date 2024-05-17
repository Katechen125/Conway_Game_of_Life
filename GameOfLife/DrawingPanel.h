#pragma once
#include "wx/wx.h"
class DrawingPanel :public wxPanel
{
public:

	DrawingPanel(wxFrame* parent);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paint);
	void SettingSize(wxSize& _size);
	
private:
	const int gridSize = 15;
};

