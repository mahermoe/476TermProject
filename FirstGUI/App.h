#pragma once
#include <wx/wx.h>
#include "UserStore.h"

class App : public wxApp
{
public:
	bool OnInit();
	int OnExit() override;
};

