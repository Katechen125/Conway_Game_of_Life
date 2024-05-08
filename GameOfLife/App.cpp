#include "App.h"
#include "wx/wx.h"

wxIMPLEMENT_APP(App);

App::App() {

}

App::~App() {

}

bool App::OnInit() {

	MainWindow* mainWindowPtr2 = new MainWindow;
	mainWindowPtr2->Show();
	return true;
}