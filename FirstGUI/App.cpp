#include "App.h"
#include "MainFrame.h"
#include <wx/wx.h>

wxIMPLEMENT_APP(App);

bool App::OnInit() {
	UserStore::Instance().LoadFromDatabase("userdata.db");

	MainFrame* mainFrame = new MainFrame("MyAPP Vault Application");
	mainFrame->SetClientSize(1800, 1000);
	mainFrame->Center();
	mainFrame->Show();
	return true;
}


int App::OnExit()
{
	UserStore::Instance().SaveToDatabase("userdata.db");
	return 0;
}
