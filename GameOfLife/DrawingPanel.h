#pragma once
#include "wx/wx.h"
class DrawingPanel :public wxPanel
{
public:

	DrawingPanel(wxFrame* parent);
	~DrawingPanel();
	void OnPaint(wxPaintEvent& paint);
	void SettingSize(wxSize& _size);
	void SetGridSize(int newSize);

private:
	int gridSize = 15;
};

