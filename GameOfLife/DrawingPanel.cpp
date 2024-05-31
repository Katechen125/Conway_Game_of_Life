#include "DrawingPanel.h"
#include "wx/wx.h" 
#include "wx/dcbuffer.h"
#include "wx/graphics.h"
#include "MainWindow.h"


wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
EVT_PAINT(DrawingPanel::OnPaint)
EVT_LEFT_UP(DrawingPanel::OnMouseUp)
wxEND_EVENT_TABLE()



DrawingPanel::DrawingPanel(MainWindow* parent, std::vector<std::vector<bool>>& GameBoard, Settings& customPanel, std::vector<std::vector<int>>& Neighbor) : wxPanel(parent, wxID_ANY, wxPoint(0, 0), wxSize(30, 30)), GameBoardRef(GameBoard), customPanelRef(customPanel), NeighborRef(Neighbor)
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
	
	int cellWidth = 0;
	int cellHeight = 0;

	if (customPanelRef.gridSize > 0)
	{
		cellWidth = WidthPanel / customPanelRef.gridSize;
		cellHeight = HeightPanel / customPanelRef.gridSize;
	}
	
	int row = 0;
	int column = 0;

	if (cellWidth > 0 && cellHeight > 0)
	{
		row = PositionX / cellWidth;
		column = PositionY / cellHeight;

	}
	

	if (GameBoardRef[row][column])
	{
		GameBoardRef[row][column] = false;
	}

	else
	{
		GameBoardRef[row][column] = true;
	}

	pParent->RefreshWindow();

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

	int cellWidth = 0;
	int cellHeight = 0;

	if (customPanelRef.gridSize > 0)
	{
		cellWidth = WidthPanel / customPanelRef.gridSize;
		cellHeight = HeightPanel / customPanelRef.gridSize;
	}

	contextPtr->SetFont(wxFontInfo(10), *wxRED);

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
				contextPtr->SetBrush(customPanelRef.GetDeadColor());
			}

			contextPtr->DrawRectangle(x, y, cellWidth, cellHeight);

			if (customPanelRef.Neighborcount)
			{
				if (NeighborRef[i][j] == 0)
				{
					continue;
				}
				wxString cellText = std::to_string(NeighborRef[i][j]);
				double textWidth, textHeight;
				contextPtr->GetTextExtent(cellText, &textWidth, &textHeight);

				contextPtr->DrawText(cellText, x + cellWidth / 2 - textWidth / 2, y + cellHeight / 2 - textHeight / 2);
			}

		}
	}

	delete contextPtr;
}

void DrawingPanel::SettingSize(wxSize& _size)
{
	SetSize(_size);

}


