#include "DrawingPanel.h"
#include "wx/wx.h" 
#include "wx/dcbuffer.h"
#include "wx/graphics.h"

DrawingPanel::DrawingPanel(wxFrame* parent) :wxPanel(parent, wxID_ANY, wxPoint(0, 0), wxSize(200, 200))
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);
	/*SetDoubleBuffered(true);*/
	this->Bind(wxEVT_PAINT, &DrawingPanel::OnPaint, this);
}

DrawingPanel::~DrawingPanel()
{
}

void DrawingPanel::OnPaint(wxPaintEvent& paint)
{
	wxAutoBufferedPaintDC dc(this);
	dc.Clear();

	wxGraphicsContext* contextPtr = wxGraphicsContext::Create(dc);

	if (!contextPtr) { return; }

	contextPtr->SetPen(*wxBLACK);
	contextPtr->SetBrush(*wxWHITE);

	for (int i = 0; i < gridSize; i++)
	{
		for (int j = 0; j < gridSize; j++)
		{
			wxDouble x = i * 10;
			wxDouble y = j * 10;
			contextPtr->DrawRectangle(x, y, 10, 10);
		}
	}
	
}
