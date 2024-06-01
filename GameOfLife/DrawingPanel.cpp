#include "DrawingPanel.h"
#include "wx/wx.h" 
#include "wx/dcbuffer.h"
#include "wx/graphics.h"
#include "MainWindow.h"


wxBEGIN_EVENT_TABLE(DrawingPanel, wxPanel)
EVT_PAINT(DrawingPanel::OnPaint)
EVT_LEFT_UP(DrawingPanel::OnMouseUp)
wxEND_EVENT_TABLE()



DrawingPanel::DrawingPanel(MainWindow* parent, std::vector<std::vector<bool>>& GameBoard, Settings& customPanel, std::vector<std::vector<int>>& Neighbor) : wxPanel(parent, wxID_ANY), pParent(parent), GameBoardRef(GameBoard), customPanelRef(customPanel), NeighborRef(Neighbor)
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

	if (customPanelRef.ShowGrid())
	{
		contextPtr->SetPen(wxTransparentColor);
	}

	else
	{

	
		contextPtr->SetPen(customPanelRef.GetGridColor());

	}


	if (customPanelRef.ShowTenGrid())
	{
		int numLines = (customPanelRef.gridSize) / 10;

		wxColor newColor = customPanelRef.GetTenGridColor();

		dc.SetPen(wxPen(newColor, 5));


		for (int i = 0; i < numLines; i++)

		{
			int lineposition = (i + 1) * 10 * cellWidth;
			wxPoint vStart(lineposition, 0);
			wxPoint vEnd(lineposition, window.y);

			dc.DrawLine(vStart, vEnd);

			int lineposition1 = (i + 1) * 10 * cellHeight;
			wxPoint hStart(0, lineposition1);
			wxPoint hEnd(window.x, lineposition1);

			dc.DrawLine(hStart, hEnd);

		}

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


	if (customPanelRef.ShowHUD())
	{
		contextPtr->SetFont(wxFontInfo(16), *wxRED);

		double textX, textY;

		int Universe = customPanelRef.gridSize;

		wxString gen = "Generation: " + std::to_string(pParent->generation);

		contextPtr->GetTextExtent(gen, &textX, &textY);

		contextPtr->DrawText(gen, 12, HeightPanel - textY - 70);


		wxString livingCell = "Living Cells: " + std::to_string(pParent->livingCells);

		contextPtr->GetTextExtent(livingCell, &textX, &textY);

		contextPtr->DrawText(livingCell, 12, HeightPanel - textY - 50);

		if (customPanelRef.ShowFinite() == true)
		{
			wxString finite = " Boundary Type: Finite";

			contextPtr->GetTextExtent(finite, &textX, &textY);

			contextPtr->DrawText(finite, 10, HeightPanel - textY - 30);
		}

		else
		{
			wxString finite = " Boundary Type: Toroidal";

			contextPtr->GetTextExtent(finite, &textX, &textY);

			contextPtr->DrawText(finite, 10, HeightPanel - textY - 30);
		}
		wxString HUDtext = " Universe Size: " + std::to_string(Universe) + " x " + std::to_string(Universe);


		contextPtr->GetTextExtent(HUDtext, &textX, &textY);

		contextPtr->DrawText(HUDtext, 10, HeightPanel - textY - 10);
	}


	delete contextPtr;
}

void DrawingPanel::SettingSize(wxSize& _size)
{
	SetSize(_size);

}


