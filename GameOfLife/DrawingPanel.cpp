#include "DrawingPanel.h"
#include "wx/wx.h" 
#include "wx/dcbuffer.h"
#include "wx/graphics.h"


wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
EVT_PAINT(DrawingPanel::OnPaint)
EVT_LEFT_UP(DrawingPanel::OnMouseUp)
wxEND_EVENT_TABLE()



DrawingPanel::DrawingPanel(wxFrame* parent, std::vector<std::vector<bool>>& GameBoard, Settings& customPanel) : wxPanel(parent, wxID_ANY, wxPoint(0, 0), wxSize(30, 30)), GameBoardRef(GameBoard), customPanelRef(customPanel)
{
	this->SetBackgroundStyle(wxBG_STYLE_PAINT);
	SetDoubleBuffered(true);

}

DrawingPanel::~DrawingPanel()
{
}

void DrawingPanel::SetGridSize(int newSize)
{
	customPanelRef.gridSize = newSize;

}

void DrawingPanel::OnMouseUp(wxMouseEvent& click)
{
	int PositionX = click.GetX();
	int PositionY = click.GetY();

	wxSize grid = GetSize();

	int WidthPanel = grid.GetWidth();
	int HeightPanel = grid.GetHeight();


	int cellWidth = WidthPanel / customPanelRef.gridSize;
	int cellHeight = HeightPanel / customPanelRef.gridSize;

	int row = PositionX / cellWidth;
	int column = PositionY / cellHeight;


	if (GameBoardRef[row][column])
	{
		GameBoardRef[row][column] = false;
	}

	else
	{
		GameBoardRef[row][column] = true;
	}

	Refresh();

}


void DrawingPanel::OnPaint(wxPaintEvent& paint)
{
	wxAutoBufferedPaintDC dc(this);
	dc.Clear();

	wxGraphicsContext* contextPtr = wxGraphicsContext::Create(dc);

	if (!contextPtr) { return; }

	contextPtr->SetPen(*wxBLACK);

	wxSize window = GetSize();
	int WidthPanel = window.GetWidth();
	int HeightPanel = window.GetHeight();


	int cellWidth = WidthPanel / customPanelRef.gridSize;
	int cellHeight = HeightPanel / customPanelRef.gridSize;

	for (int i = 0; i < customPanelRef.gridSize; i++)
	{
		for (int j = 0; j < customPanelRef.gridSize; j++)
		{
			int x = i * cellWidth;
			int y = j * cellHeight;

			if (GameBoardRef[i][j] == true)
			{
				contextPtr->SetBrush(customPanelRef.GetLivingColor());
			}

			else
			{
				contextPtr->SetBrush(*wxWHITE);
			}

			contextPtr->DrawRectangle(x, y, cellWidth, cellHeight);
		}
	}

}

void DrawingPanel::SettingSize(wxSize& _size)
{
	SetSize(_size);

}


