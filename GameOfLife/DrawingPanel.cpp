#include "DrawingPanel.h"
#include "wx/wx.h" 
#include "wx/dcbuffer.h"
#include "wx/graphics.h"

DrawingPanel::DrawingPanel(wxFrame* parent) :wxPanel(parent, wxID_ANY, wxPoint(0, 0), wxSize(30, 30))
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);
	SetDoubleBuffered(true);
	this->Bind(wxEVT_PAINT, &DrawingPanel::OnPaint, this);
}

DrawingPanel::~DrawingPanel()
{
}

void DrawingPanel::SetGridSize(int newSize)
{
	gridSize = newSize;
}

void DrawingPanel::OnPaint(wxPaintEvent& paint)
{
	wxAutoBufferedPaintDC dc(this);
	dc.Clear();

	wxGraphicsContext* contextPtr = wxGraphicsContext::Create(dc);

	if (!contextPtr) { return; }

	contextPtr->SetPen(*wxBLACK);
	contextPtr->SetBrush(*wxWHITE);

	wxSize window = GetSize();
	int WidthPanel = window.GetWidth();
	int HeightPanel = window.GetHeight();

	int cellWidth = WidthPanel / gridSize;
	int cellHeight = HeightPanel / gridSize;

	for (int i = 0; i < gridSize; i++)
	{
		for (int j = 0; j < gridSize; j++)
		{
			int x = i * cellWidth;
			int y = j * cellHeight;
			contextPtr->DrawRectangle(x, y, cellWidth, cellHeight);
		}
	}

}

void DrawingPanel::SettingSize(wxSize& _size)
{
	wxPanel::SetSize(_size);

}


