#include "MainFrame.h"
#include <wx/wx.h>
#include <wx/sizer.h>

MainFrame::MainFrame(const wxString& title) : wxFrame(nullptr, wxID_ANY, title) {
	
	// Setup Clipboard Timer
	clipboardTimer = new wxTimer(this);
	Bind(wxEVT_TIMER, &MainFrame::OnClipboardTimer, this, clipboardTimer->GetId());

	// Setup Inactivity Timer
	inactivityTimer = new wxTimer(this);
	Bind(wxEVT_TIMER, &MainFrame::OnInactivityTimeout, this, inactivityTimer->GetId());
	Bind(wxEVT_KEY_DOWN, &MainFrame::OnUserActivity, this);
	Bind(wxEVT_LEFT_DOWN, &MainFrame::OnUserActivity, this);
	Bind(wxEVT_RIGHT_DOWN, &MainFrame::OnUserActivity, this);
	Bind(wxEVT_MOTION, &MainFrame::OnUserActivity, this);
	Bind(wxEVT_ENTER_WINDOW, &MainFrame::OnUserActivity, this);
	Bind(wxEVT_MOTION, &MainFrame::OnUserActivity, this);
	Bind(wxEVT_MOUSEWHEEL, &MainFrame::OnUserActivity, this);
	Bind(wxEVT_IDLE, &MainFrame::OnUserActivity, this);

	// Initialize Panels/Pages
	SetSize(1920, 1080);

	wxBoxSizer* mainSizer = new wxBoxSizer(wxHORIZONTAL);

	this->StartupPage = new wxPanel(this);
	this->VaultPage = new wxPanel(this);
	this->CardVaultPage = new wxScrolledWindow(this);
	this->LoginsVaultPage = new wxScrolledWindow(this);
	this->ForgotPassPage = new wxScrolledWindow(this);

	this->VaultPage->Hide(); // Starts Hidden!
	this->CardVaultPage->Hide(); // Starts Hidden!
	this->LoginsVaultPage->Hide(); // Starts Hidden!
	this->ForgotPassPage->Hide(); // Starts Hidden! 

	// Setup Sizer
	mainSizer->Add(this->StartupPage, 1, wxEXPAND);
	mainSizer->Add(this->VaultPage, 1, wxEXPAND);
	mainSizer->Add(this->CardVaultPage, 1, wxEXPAND);
	mainSizer->Add(this->LoginsVaultPage, 1, wxEXPAND);
	mainSizer->Add(this->ForgotPassPage, 1, wxEXPAND);
	SetSizer(mainSizer);

	// ------------------------------------ STARTUP PAGE ------------------------------------ \\
	
	// Initialize Buttons
	this->loginButton = new wxButton(this->StartupPage, wxID_ANY, "LOGIN", wxPoint(700, 700), wxSize(200, 50));
	this->registerButton = new wxButton(this->StartupPage, wxID_ANY, "REGISTER", wxPoint(900, 700), wxSize(200, 50)); // 
	forgotPButton = new wxButton(this->StartupPage, wxID_ANY, "FORGOT PASSWORD", wxPoint(750, 425), wxSize(150, -1));
	generatePasswordButton = new wxButton(this->StartupPage, wxID_ANY, "GENERATE STRONG PASSWORD", wxPoint(525, 375), wxSize(200, -1));
	passInputMaskerButton = new wxButton(this->StartupPage, wxID_ANY, "Show", wxPoint(1050, 400), wxSize(50, -1));
	copyStrongPasswordButton = new wxButton(this->StartupPage, wxID_ANY, "Copy", wxPoint(525, 425), wxSize(50, -1));

	// Create and Initialize Static Text
	wxStaticText* usernameText = new wxStaticText(this->StartupPage, wxID_ANY, "USERNAME", wxPoint(750, 280), wxSize(300, -1));
	wxStaticText* passwordText = new wxStaticText(this->StartupPage, wxID_ANY, "PASSWORD", wxPoint(750, 380), wxSize(300, -1));
	wxStaticText* q1Text = new wxStaticText(this->StartupPage, wxID_ANY, "What is your favorite food?", wxPoint(1400, 280), wxSize(200, -1));
	wxStaticText* q2Text = new wxStaticText(this->StartupPage, wxID_ANY, "What is your favorite color?", wxPoint(1400, 380), wxSize(200, -1));
	wxStaticText* q3Text = new wxStaticText(this->StartupPage, wxID_ANY, "What is your favorite animal?", wxPoint(1400, 480), wxSize(200, -1));

	wxFont bigFont(20, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
	wxStaticText* titleText = new wxStaticText(StartupPage, wxID_ANY, "MYAPP STARTUP PAGE", wxPoint(750, 25), wxSize(200, -1));
	titleText->SetFont(bigFont);

	// Initialize Textboxes
	this->UsernameInputBox = new wxTextCtrl(this->StartupPage, wxID_ANY, "", wxPoint(750, 300), wxSize(300, -1));
	this->PasswordInputBox = new wxTextCtrl(this->StartupPage, wxID_ANY, "", wxPoint(750, 400), wxSize(300, -1), wxTE_PASSWORD);
	
	this->Answer1InputBox = new wxTextCtrl(this->StartupPage, wxID_ANY, "", wxPoint(1400, 300), wxSize(200, -1));
	this->Answer2InputBox = new wxTextCtrl(this->StartupPage, wxID_ANY, "", wxPoint(1400, 400), wxSize(200, -1));
	this->Answer3InputBox = new wxTextCtrl(this->StartupPage, wxID_ANY, "", wxPoint(1400, 500), wxSize(200, -1));

	this->strongPassReadOnly = new wxTextCtrl(this->StartupPage, wxID_ANY, "", wxPoint(525, 400), wxSize(200, -1), wxTE_READONLY);
	
	// Setup Text Changed Binding
	this->UsernameInputBox->Bind(wxEVT_TEXT, &MainFrame::OnUserTextChanged, this);
	this->PasswordInputBox->Bind(wxEVT_TEXT, &MainFrame::OnPasswordTextChanged, this);

	// this->Answer1InputBox->Bind(wxEVT_TEXT, &MainFrame::OnAnswer1TextChange, this);
	// this->Answer2InputBox->Bind(wxEVT_TEXT, &MainFrame::OnAnswer2TextChange, this);
	// this->Answer3InputBox->Bind(wxEVT_TEXT, &MainFrame::OnAnswer3TextChange, this);

	// Setup Button Binding
	this->loginButton->Bind(wxEVT_BUTTON, &MainFrame::OnLoginButtonClicked, this);
	this->registerButton->Bind(wxEVT_BUTTON, &MainFrame::OnRegisterButtonClicked, this);
	forgotPButton->Bind(wxEVT_BUTTON, &MainFrame::OnForgotPassButtonClicked, this);
	generatePasswordButton->Bind(wxEVT_BUTTON, &MainFrame::OnGeneratePassButtonClicked, this);
	passInputMaskerButton->Bind(wxEVT_BUTTON, &MainFrame::OnMaskerButtonClicked, this);
	copyStrongPasswordButton->Bind(wxEVT_BUTTON, &MainFrame::OnCopyStrongPassClicked, this);


	// ------------------------------------ VAULT PAGE ------------------------------------ \\
	
	// Initialize Buttons
	this->logoutButton = new wxButton(this->VaultPage, wxID_ANY, "LOGOUT", wxPoint(800, 900), wxSize(200, 50));
	this->cardSquare = new wxPanel(VaultPage, wxID_ANY, wxPoint(550, 200), wxSize(300, 300));
	cardSquare->SetBackgroundColour(wxColour(200, 220, 255));
	this->loginsSquare = new wxPanel(VaultPage, wxID_ANY, wxPoint(950, 200), wxSize(300, 300));
	this->loginsSquare->SetBackgroundColour(wxColour(200, 255, 200));

	// Create and Initialize Static Text
	wxFont vaultTitleFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
	wxStaticText* vaultTitle = new wxStaticText(VaultPage, wxID_ANY, "VAULT PAGE", wxPoint(800, 25), wxSize(200, -1));
	vaultTitle->SetFont(vaultTitleFont);

	wxFont squareFont(24, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
	wxStaticText* cardLabel = new wxStaticText(cardSquare, wxID_ANY, "CARDS", wxPoint(90, 130));
	wxStaticText* loginLabel = new wxStaticText(loginsSquare, wxID_ANY, "LOGINS", wxPoint(90, 130));
	cardLabel->SetFont(squareFont);
	loginLabel->SetFont(squareFont);

	// Setup Button Binding
	this->logoutButton->Bind(wxEVT_BUTTON, &MainFrame::OnLogoutButtonClicked, this);
	this->cardSquare->Bind(wxEVT_LEFT_DOWN, &MainFrame::OnCardsSquareClicked, this);
	this->loginsSquare->Bind(wxEVT_LEFT_DOWN, &MainFrame::OnLoginsSquareClicked, this);


	// ------------------------------------ CARD VAULT PAGE ------------------------------------ \\

	// Main Sizer
	wxBoxSizer* cardPageSizer = new wxBoxSizer(wxVERTICAL);
	CardVaultPage->SetSizer(cardPageSizer);

	// Create and Initialize Static Text
	wxStaticText* cardPageTitle = new wxStaticText(CardVaultPage, wxID_ANY, "CARD VAULT", wxPoint(-1, -1));
	cardPageTitle->SetFont(vaultTitleFont);
	cardPageSizer->Add(cardPageTitle, 0, wxALIGN_CENTER | wxTOP, 25);

	// Input fields
	cardTypeInputBox = new wxTextCtrl(CardVaultPage, wxID_ANY, "", wxDefaultPosition, wxSize(100, -1));
	cardNumberInputBox = new wxTextCtrl(CardVaultPage, wxID_ANY, "", wxDefaultPosition, wxSize(200, -1));
	cardExpiryInputBox = new wxTextCtrl(CardVaultPage, wxID_ANY, "", wxDefaultPosition, wxSize(80, -1));
	cardCvvInputBox = new wxTextCtrl(CardVaultPage, wxID_ANY, "", wxDefaultPosition, wxSize(60, -1));

	// Add Card Button
	addCardButton = new wxButton(CardVaultPage, wxID_ANY, "ADD CARD");
	

	// Row Sizer: Adding Cards
	wxBoxSizer* addRowSizerCards = new wxBoxSizer(wxHORIZONTAL);
	addRowSizerCards->Add(new wxStaticText(CardVaultPage, wxID_ANY, "Type:"), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
	addRowSizerCards->Add(cardTypeInputBox, 0, wxRIGHT, 10);
	addRowSizerCards->Add(new wxStaticText(CardVaultPage, wxID_ANY, "Number:"), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
	addRowSizerCards->Add(cardNumberInputBox, 0, wxRIGHT, 10);
	addRowSizerCards->Add(new wxStaticText(CardVaultPage, wxID_ANY, "Expiry:"), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
	addRowSizerCards->Add(cardExpiryInputBox, 0, wxRIGHT, 10);
	addRowSizerCards->Add(new wxStaticText(CardVaultPage, wxID_ANY, "CVV:"), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
	addRowSizerCards->Add(cardCvvInputBox, 0, wxRIGHT, 10);
	addRowSizerCards->Add(addCardButton, 0);
	cardPageSizer->Add(addRowSizerCards, 0, wxALIGN_CENTER | wxALL, 10);

	// Grid Sizer: Card container
	cardGridSizer = new wxFlexGridSizer(3, 10, 10);
	cardGridSizer->AddGrowableCol(0);
	cardGridSizer->AddGrowableCol(1);
	cardGridSizer->AddGrowableCol(2);
	cardPageSizer->Add(cardGridSizer, 1, wxEXPAND | wxALL, 20);

	// Back Button
	this->backButtonCards = new wxButton(this->CardVaultPage, wxID_ANY, "BACK");
	cardPageSizer->Add(backButtonCards, 0, wxALIGN_CENTER | wxBOTTOM, 20);

	// Setup Button Binding
	this->backButtonCards->Bind(wxEVT_BUTTON, &MainFrame::OnBackFromCards, this);
	addCardButton->Bind(wxEVT_BUTTON, &MainFrame::OnAddCardClicked, this);

	CardVaultPage->SetScrollRate(10, 10);

	// ------------------------------------ LOGINS VAULT PAGE ------------------------------------ \\
	
	// Main Sizer
	wxBoxSizer* loginsPageSizer = new wxBoxSizer(wxVERTICAL);
	LoginsVaultPage->SetSizer(loginsPageSizer);

	// Create and Initialize Static Text
	wxStaticText* loginsPageTItle = new wxStaticText(LoginsVaultPage, wxID_ANY, "LOGINS VAULT", wxPoint(-1, -1));
	loginsPageTItle->SetFont(vaultTitleFont);
	loginsPageSizer->Add(loginsPageTItle, 0, wxALIGN_CENTER | wxTOP, 25);

	// Input fields
	loginSitenameInputBox = new wxTextCtrl(LoginsVaultPage, wxID_ANY, "", wxDefaultPosition, wxSize(100, -1));
	loginUsernameInputBox = new wxTextCtrl(LoginsVaultPage, wxID_ANY, "", wxDefaultPosition, wxSize(200, -1));
	loginPasswordInputBox = new wxTextCtrl(LoginsVaultPage, wxID_ANY, "", wxDefaultPosition, wxSize(80, -1));

	// Add Logins Button
	addLoginButton = new wxButton(LoginsVaultPage, wxID_ANY, "ADD LOGIN");

	// Row Sizer: Adding Logins
	wxBoxSizer* addRowSizerLogins = new wxBoxSizer(wxHORIZONTAL);
	addRowSizerLogins->Add(new wxStaticText(LoginsVaultPage, wxID_ANY, "Site Name:"), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
	addRowSizerLogins->Add(loginSitenameInputBox, 0, wxRIGHT, 10);
	addRowSizerLogins->Add(new wxStaticText(LoginsVaultPage, wxID_ANY, "Username:"), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
	addRowSizerLogins->Add(loginUsernameInputBox, 0, wxRIGHT, 10);
	addRowSizerLogins->Add(new wxStaticText(LoginsVaultPage, wxID_ANY, "Password:"), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
	addRowSizerLogins->Add(loginPasswordInputBox, 0, wxRIGHT, 10);
	addRowSizerLogins->Add(addLoginButton, 0);
	loginsPageSizer->Add(addRowSizerLogins, 0, wxALIGN_CENTER | wxALL, 10);

	// Grid Sizer: Logins container
	loginsGridSizer = new wxFlexGridSizer(3, 10, 10);
	loginsGridSizer->AddGrowableCol(0);
	loginsGridSizer->AddGrowableCol(1);
	loginsGridSizer->AddGrowableCol(2);
	loginsPageSizer->Add(loginsGridSizer, 1, wxEXPAND | wxALL, 20);

	// Back Button
	this->backButtonLogins = new wxButton(LoginsVaultPage, wxID_ANY, "BACK");
	loginsPageSizer->Add(backButtonLogins, 0, wxALIGN_CENTER | wxBOTTOM, 20);

	// Setup Button Binding
	this->backButtonLogins->Bind(wxEVT_BUTTON, &MainFrame::OnBackFromLogins, this);
	addLoginButton->Bind(wxEVT_BUTTON, &MainFrame::OnAddLoginClicked, this);

	LoginsVaultPage->SetScrollRate(10, 10);
	
	// ------------------------------------ Forgot Password Page ------------------------------------ \\

	wxBoxSizer* forgotPSizer = new wxBoxSizer(wxVERTICAL);
	ForgotPassPage->SetSizer(forgotPSizer);

	// Create and Initialize Static Text
	wxStaticText* forgotPassTitle = new wxStaticText(ForgotPassPage, wxID_ANY, "FORGOT PASSWORD", wxPoint(-1, -1));
	forgotPassTitle->SetFont(vaultTitleFont);
	forgotPSizer->Add(forgotPassTitle, 0, wxALIGN_CENTER | wxTOP, 25);

	// Input fields
	fpUsernameInputBox = new wxTextCtrl(ForgotPassPage, wxID_ANY, "", wxDefaultPosition, wxSize(200, -1));
	fpNewPasswordInputBox = new wxTextCtrl(ForgotPassPage, wxID_ANY, "", wxDefaultPosition, wxSize(200, -1));
	fpConfirmNewPasswordInputBox = new wxTextCtrl(ForgotPassPage, wxID_ANY, "", wxDefaultPosition, wxSize(200, -1));
	fpAnswer1InputBox = new wxTextCtrl(ForgotPassPage, wxID_ANY, "", wxDefaultPosition, wxSize(200, -1));
	fpAnswer2InputBox = new wxTextCtrl(ForgotPassPage, wxID_ANY, "", wxDefaultPosition, wxSize(200, -1));
	fpAnswer3InputBox = new wxTextCtrl(ForgotPassPage, wxID_ANY, "", wxDefaultPosition, wxSize(200, -1));

	// Add Confirm Forgot Pass Button
	forgotPButtonConfirm = new wxButton(ForgotPassPage, wxID_ANY, "CONFIRM FORGOT PASSWORD");

	// Add rest of Elements to Vertical Sizer
	forgotPSizer->Add(new wxStaticText(ForgotPassPage, wxID_ANY, "Email/Username:"), 0, wxALIGN_CENTER | wxTOP, 100);
	forgotPSizer->Add(fpUsernameInputBox, 0, wxALIGN_CENTER | wxTOP, 5);
	forgotPSizer->Add(new wxStaticText(ForgotPassPage, wxID_ANY, "New Password"), 0, wxALIGN_CENTER | wxTOP, 25);
	forgotPSizer->Add(fpNewPasswordInputBox, 0, wxALIGN_CENTER | wxTOP, 5);
	forgotPSizer->Add(new wxStaticText(ForgotPassPage, wxID_ANY, "Confirm New Password:"), 0, wxALIGN_CENTER | wxTOP, 25);
	forgotPSizer->Add(fpConfirmNewPasswordInputBox, 0, wxALIGN_CENTER | wxTOP, 5);

	forgotPSizer->Add(new wxStaticText(ForgotPassPage, wxID_ANY, "What is your favorite food?"), 0, wxALIGN_CENTER | wxTOP, 25);
	forgotPSizer->Add(fpAnswer1InputBox, 0, wxALIGN_CENTER | wxTOP, 5);
	forgotPSizer->Add(new wxStaticText(ForgotPassPage, wxID_ANY, "What is your favorite color?"), 0, wxALIGN_CENTER | wxTOP, 25);
	forgotPSizer->Add(fpAnswer2InputBox, 0, wxALIGN_CENTER | wxTOP, 5);
	forgotPSizer->Add(new wxStaticText(ForgotPassPage, wxID_ANY, "What is your favorite animal?"), 0, wxALIGN_CENTER | wxTOP, 25);
	forgotPSizer->Add(fpAnswer3InputBox, 0, wxALIGN_CENTER | wxTOP, 5);


	forgotPSizer->Add(forgotPButtonConfirm, 0, wxALIGN_CENTER | wxTOP | wxBOTTOM, 20);

	// Back Button
	backButtonFp = new wxButton(ForgotPassPage, wxID_ANY, "BACK");
	forgotPSizer->Add(backButtonFp, 0, wxALIGN_CENTER | wxTOP, 20);

	// Setup Button Binding
	backButtonFp->Bind(wxEVT_BUTTON, &MainFrame::OnBackFromFp, this);
	forgotPButtonConfirm->Bind(wxEVT_BUTTON, &MainFrame::OnConfirmFp, this);

	LoginsVaultPage->SetScrollRate(10, 10);

	// ------------------------------------ END ------------------------------------ \\

	CreateStatusBar();
	SetSizerAndFit(mainSizer);
	mainSizer->Layout();
}

void MainFrame::RefreshCardVaultPage()
{
	// Clear old panels
	cardGridSizer->Clear(true); 

	// Rebuild the Cards
	UserData* data = UserSession::Instance().GetUserData();
	for (int i = 0; i < data->getCardCount(); i++) {
		CardItem card = data->cardItems[i];
		cardGridSizer->Add(CreateCardPanel(CardVaultPage, card), 1, wxEXPAND | wxALL, 10);
	}

	CardVaultPage->Layout();
	CardVaultPage->FitInside();
}

void MainFrame::RefreshLoginsVaultPage()
{
	// Clear old panels
	loginsGridSizer->Clear(true);

	// Rebuild the Cards
	UserData* data = UserSession::Instance().GetUserData();
	for (int i = 0; i < data->getLoginCount(); i++) {
		LoginItem login = data->loginItems[i];
		loginsGridSizer->Add(CreateLoginsPanel(LoginsVaultPage, login), 1, wxEXPAND | wxALL, 10);
	}

	LoginsVaultPage->Layout();
	LoginsVaultPage->FitInside();
}

wxPanel* MainFrame::CreateCardPanel(wxWindow* parent, const CardItem& card)
{
	wxPanel* p = new wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(300, 150));
	p->SetBackgroundColour(wxColour(230, 230, 230));

	wxBoxSizer* s = new wxBoxSizer(wxVERTICAL);

	s->Add(new wxTextCtrl(p, wxID_ANY, "Type: " + card.getCardType(), wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE), 0, wxEXPAND | wxALL, 5);

	// Row for Number
	wxBoxSizer* numberRow = new wxBoxSizer(wxHORIZONTAL);
	wxTextCtrl* numberCtrl = new wxTextCtrl(p, wxID_ANY, "Number: **** **** **** ****", wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE);
	wxButton* copyNumberBtn = new wxButton(p, wxID_ANY, "Copy");
	numberRow->Add(numberCtrl, 1, wxEXPAND | wxRIGHT, 5);
	numberRow->Add(copyNumberBtn, 0);
	s->Add(numberRow, 0, wxEXPAND | wxALL, 5);

	// Row for Expiry
	wxBoxSizer* expiryRow = new wxBoxSizer(wxHORIZONTAL);
	wxTextCtrl* expiryCtrl = new wxTextCtrl(p, wxID_ANY, "Expiry: **/**", wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE);
	wxButton* copyExpiryBtn = new wxButton(p, wxID_ANY, "Copy");
	expiryRow->Add(expiryCtrl, 1, wxEXPAND | wxRIGHT, 5);
	expiryRow->Add(copyExpiryBtn, 0);
	s->Add(expiryRow, 0, wxEXPAND | wxALL, 5);

	// Row for CVV
	wxBoxSizer* cvvRow = new wxBoxSizer(wxHORIZONTAL);
	wxTextCtrl* cvvCtrl = new wxTextCtrl(p, wxID_ANY, "CVV: ***", wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE);
	wxButton* copyCvvBtn = new wxButton(p, wxID_ANY, "Copy");
	cvvRow->Add(cvvCtrl, 1, wxEXPAND | wxRIGHT, 5);
	cvvRow->Add(copyCvvBtn, 0);
	s->Add(cvvRow, 0, wxEXPAND | wxALL, 5);

	// Buttons row
	wxBoxSizer* btnSizer = new wxBoxSizer(wxHORIZONTAL);

	wxButton* toggleBtn = new wxButton(p, wxID_ANY, "Show");
	wxButton* deleteBtn = new wxButton(p, wxID_ANY, "Delete");
	wxButton* modifyBtn = new wxButton(p, wxID_ANY, "Modify");

	btnSizer->Add(toggleBtn, 0, wxRIGHT, 5);
	btnSizer->Add(deleteBtn, 0);
	btnSizer->Add(modifyBtn, 0);


	s->Add(btnSizer, 0, wxTOP | wxALIGN_RIGHT, 5);

	// Bind toggle logic with Proxy
	toggleBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) mutable {
		static bool hidden = true;
		hidden = !hidden;

		CardItemProxy proxy(card);
		if (!hidden) proxy.toggle();

		numberCtrl->SetValue("Number: " + proxy.getNumber());
		expiryCtrl->SetValue("Expiry: " + proxy.getExpiry());
		cvvCtrl->SetValue("CVV: " + proxy.getCvv());
		toggleBtn->SetLabel(hidden ? "Show" : "Hide");
	});

	// Bind Delete Button
	deleteBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		UserData* u = UserSession::Instance().GetUserData();
		u->removeCardItemById(card.getId());
		UserStore::Instance().SaveToDatabase("userdata.db"); // Save DB
		RefreshCardVaultPage();
	});

	// Bind Modify Button
	modifyBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		std::string type = cardTypeInputBox->GetValue().ToStdString();
		std::string number = cardNumberInputBox->GetValue().ToStdString();
		std::string expiry = cardExpiryInputBox->GetValue().ToStdString();
		std::string cvv = cardCvvInputBox->GetValue().ToStdString();

		if (type.empty() || number.empty() || expiry.empty() || cvv.empty()) {
			wxMessageBox("Please fill all fields before modifying a card.", "Error");
			return;
		}
		
		UserData* u = UserSession::Instance().GetUserData();
		CardItem* existing = u->getCardItemById(card.getId());
		if (existing) {
			existing->setCardType(type);
			existing->setNumber(number);
			existing->setExpiryDate(expiry);
			existing->setCvv(cvv);

			// Uppercase Temp Var for n/a N/A
			std::string nonExpiryCheck = existing->getExpiry();
			std::transform(nonExpiryCheck.begin(), nonExpiryCheck.end(), nonExpiryCheck.begin(), ::toupper);

			// UserSession check expiry and format if it applies
			if (nonExpiryCheck != "N/A") {
				UserSession::Instance().checkCardExpiryDate(existing->getId());
			}
		}
		else {
			wxMessageBox("Card Item Doesn't Exist?!", "Program Error");
		}

		// Clear Inputs
		cardTypeInputBox->Clear();
		cardNumberInputBox->Clear();
		cardExpiryInputBox->Clear();
		cardCvvInputBox->Clear();

		UserStore::Instance().SaveToDatabase("userdata.db"); // Save DB
		RefreshCardVaultPage();
	});

	// Copy buttons
	copyNumberBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		if (wxTheClipboard->Open()) {
			wxTheClipboard->SetData(new wxTextDataObject(card.getNumber()));
			wxTheClipboard->Close();
			clipboardTimer->Start(clipboardTimeoutMs, wxTIMER_ONE_SHOT);
			wxLogStatus(this, "Copied card number to clipboard");
		}
	});

	copyExpiryBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		if (wxTheClipboard->Open()) {
			wxTheClipboard->SetData(new wxTextDataObject(card.getExpiry()));
			wxTheClipboard->Close();
			clipboardTimer->Start(clipboardTimeoutMs, wxTIMER_ONE_SHOT);
			wxLogStatus(this, "Copied expiry date to clipboard");
		}
	});

	copyCvvBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		if (wxTheClipboard->Open()) {
			wxTheClipboard->SetData(new wxTextDataObject(card.getCvv()));
			wxTheClipboard->Close();
			clipboardTimer->Start(clipboardTimeoutMs, wxTIMER_ONE_SHOT);
			wxLogStatus(this, "Copied CVV to clipboard");
		}
	});

	p->SetSizer(s);

	return p;
}

wxPanel* MainFrame::CreateLoginsPanel(wxWindow* parent, const LoginItem& login)
{
	wxPanel* p = new wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(300, 150));
	p->SetBackgroundColour(wxColour(230, 230, 230));

	wxBoxSizer* s = new wxBoxSizer(wxVERTICAL);

	s->Add(new wxTextCtrl(p, wxID_ANY, "Type: " + login.getSiteName(), wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE), 0, wxEXPAND | wxALL, 5);

	// Username row
	wxBoxSizer* usernameRow = new wxBoxSizer(wxHORIZONTAL);
	wxTextCtrl* usernameCtrl = new wxTextCtrl(p, wxID_ANY, "Username: ****", wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE);
	wxButton* copyUsernameBtn = new wxButton(p, wxID_ANY, "Copy");
	usernameRow->Add(usernameCtrl, 1, wxEXPAND | wxRIGHT, 5);
	usernameRow->Add(copyUsernameBtn, 0);
	s->Add(usernameRow, 0, wxEXPAND | wxALL, 5);

	// Password row
	wxBoxSizer* passwordRow = new wxBoxSizer(wxHORIZONTAL);
	wxTextCtrl* passwordCtrl = new wxTextCtrl(p, wxID_ANY, "Password: ****", wxDefaultPosition, wxDefaultSize, wxTE_READONLY | wxBORDER_NONE);
	wxButton* copyPasswordBtn = new wxButton(p, wxID_ANY, "Copy");
	passwordRow->Add(passwordCtrl, 1, wxEXPAND | wxRIGHT, 5);
	passwordRow->Add(copyPasswordBtn, 0);
	s->Add(passwordRow, 0, wxEXPAND | wxALL, 5);

	// Buttons row
	wxBoxSizer* btnSizer = new wxBoxSizer(wxHORIZONTAL);

	wxButton* toggleBtn = new wxButton(p, wxID_ANY, "Show");
	wxButton* deleteBtn = new wxButton(p, wxID_ANY, "Delete");
	wxButton* modifyBtn = new wxButton(p, wxID_ANY, "Modify");

	btnSizer->Add(toggleBtn, 0, wxRIGHT, 5);
	btnSizer->Add(deleteBtn, 0);
	btnSizer->Add(modifyBtn, 0);

	s->Add(btnSizer, 0, wxTOP | wxALIGN_RIGHT, 5);

	// Bind toggle logic with Proxy
	toggleBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) mutable {
		static bool hidden = true;
		hidden = !hidden;

		LoginItemProxy proxy(login);
		if (!hidden) proxy.toggle();

		usernameCtrl->SetValue("Username: " + proxy.getUsername());
		passwordCtrl->SetValue("Password: " + proxy.getPassword());
		toggleBtn->SetLabel(hidden ? "Show" : "Hide");
	});

	// Bind Delete Button
	deleteBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		UserData* u = UserSession::Instance().GetUserData();
		u->removeLoginItemById(login.getId());
		UserStore::Instance().SaveToDatabase("userdata.db"); // Save DB
		RefreshLoginsVaultPage();
	});

	// Bind Modify Button
	modifyBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		std::string sitename = loginSitenameInputBox->GetValue().ToStdString();
		std::string username = loginUsernameInputBox->GetValue().ToStdString();
		std::string password = loginPasswordInputBox->GetValue().ToStdString();

		if (sitename.empty() || username.empty() || password.empty()) {
			wxMessageBox("Please fill all fields before modifying a login item.", "Error");
			return;
		}

		UserData* u = UserSession::Instance().GetUserData();
		LoginItem* existing = u->getLoginItemById(login.getId());
		if (existing) {
			existing->setSiteName(sitename);
			existing->setUsername(username);
			existing->setPassword(password);

			UserSession::Instance().checkItemPasswordStrength(existing->getId());
		}
		else {
			wxMessageBox("Login Item Doesn't Exist?!", "Program Error");
		}

		// Clear Inputs
		loginSitenameInputBox->Clear();
		loginUsernameInputBox->Clear();
		loginPasswordInputBox->Clear();

		UserStore::Instance().SaveToDatabase("userdata.db"); // Save DB
		RefreshLoginsVaultPage();
	});

	// Copy buttons
	copyUsernameBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		if (wxTheClipboard->Open()) {
			wxTheClipboard->SetData(new wxTextDataObject(login.getUsername()));
			wxTheClipboard->Close();
			clipboardTimer->Start(clipboardTimeoutMs, wxTIMER_ONE_SHOT);
			wxLogStatus(this, "Copied username to clipboard");
		}
	});

	copyPasswordBtn->Bind(wxEVT_BUTTON, [=](wxCommandEvent&) {
		if (wxTheClipboard->Open()) {
			wxTheClipboard->SetData(new wxTextDataObject(login.getPassword()));
			wxTheClipboard->Close();
			clipboardTimer->Start(clipboardTimeoutMs, wxTIMER_ONE_SHOT);
			wxLogStatus(this, "Copied password to clipboard");
		}
	});

	p->SetSizer(s);

	return p;
}

void MainFrame::SetFieldValid(wxTextCtrl* field)
{
	// field->SetBackgroundColour(*wxWHITE);
	field->SetToolTip("");
	field->Refresh();
}

void MainFrame::SetFieldInvalid(wxTextCtrl* field, const wxString& message)
{
	// field->SetBackgroundColour(wxColour(255, 200, 200));
	field->SetToolTip(message);
	field->Refresh();
}

void MainFrame::OnLoginButtonClicked(wxCommandEvent& evt) {
	std::string email = UsernameInputBox->GetValue().ToStdString();
	std::transform(email.begin(), email.end(), email.begin(), ::toupper);
	std::string pass = PasswordInputBox->GetValue().ToStdString();

	if (!UserStore::Instance().ValidateUser(email, pass)) {
		wxMessageBox("Invalid username or password", "Login Error");
		return;
	}

	// Start session after validating user
	UserSession::Instance().StartSession(email);

	// Start inactivity timer
	inactivityTimer->Start(inactivityTimeoutMs, wxTIMER_ONE_SHOT);

	// Page Switching
	StartupPage->Hide();
	VaultPage->Show();
	Layout();

	RefreshCardVaultPage();
	RefreshLoginsVaultPage();

	UserSession::Instance().attach(this); // Observer Pattern for Notifications
	UserSession::Instance().checkPasswordStrength();

	wxMessageBox("Login successful!");
}

void MainFrame::OnLogoutButtonClicked(wxCommandEvent& evt)
{
	if (!UserSession::Instance().isLoggedIn()) {
		return; // Not logged in
	}

	UserSession::Instance().EndSession();

	// Stop inactivity timer
	inactivityTimer->Stop();

	// Page Switching
	VaultPage->Hide();
	StartupPage->Show();
	Layout();

	// Clear Everything
	// UsernameInputBox->Clear();
	// PasswordInputBox->Clear();
	Answer1InputBox->Clear();
	Answer2InputBox->Clear();
	Answer3InputBox->Clear();
	strongPassReadOnly->Clear();
	fpUsernameInputBox->Clear();
	fpNewPasswordInputBox->Clear();
	fpConfirmNewPasswordInputBox->Clear();
	fpAnswer1InputBox->Clear();
	fpAnswer2InputBox->Clear();
	fpAnswer3InputBox->Clear();
	
	UserSession::Instance().detach(this); // Observer Pattern for Notifications
	wxMessageBox("Logged out successfully.");
}

void MainFrame::OnRegisterButtonClicked(wxCommandEvent& evt)
{
	std::string email = UsernameInputBox->GetValue().ToStdString();
	std::transform(email.begin(), email.end(), email.begin(), ::toupper);
	std::string pass = PasswordInputBox->GetValue().ToStdString();
	std::string answer1 = Answer1InputBox->GetValue().ToStdString();
	std::string answer2 = Answer2InputBox->GetValue().ToStdString();
	std::string answer3 = Answer3InputBox->GetValue().ToStdString();
	std::transform(answer1.begin(), answer1.end(), answer1.begin(), ::toupper);
	std::transform(answer2.begin(), answer2.end(), answer2.begin(), ::toupper);
	std::transform(answer3.begin(), answer3.end(), answer3.begin(), ::toupper);

	// Check if empty
	if (email.empty() || pass.empty() || answer1.empty() || answer2.empty() || answer3.empty()) {
		wxMessageBox("Please fill all fields before registering.", "Error");
		return;
	}

	// Check if its a valid email
	if (!UserStore::Instance().isValidEmail(email)) {
		wxMessageBox("Please enter a valid email address.", "Invalid Email");
		return;
	}

	bool success = UserStore::Instance().RegisterUser(email, pass, answer1, answer2, answer3);

	if (!success) {
		wxMessageBox("Email already registered!", "Registration Failed");
		return;
	}

	// Clear Everything
	// UsernameInputBox->Clear();
	// PasswordInputBox->Clear();
	Answer1InputBox->Clear();
	Answer2InputBox->Clear();
	Answer3InputBox->Clear();
	strongPassReadOnly->Clear();
	fpUsernameInputBox->Clear();
	fpNewPasswordInputBox->Clear();
	fpConfirmNewPasswordInputBox->Clear();
	fpAnswer1InputBox->Clear();
	fpAnswer2InputBox->Clear();
	fpAnswer3InputBox->Clear();

	UserStore::Instance().SaveToDatabase("userdata.db"); // Save DB

	wxMessageBox("Account successfully created! You can now login.");
}

void MainFrame::OnForgotPassButtonClicked(wxCommandEvent& evt)
{
	StartupPage->Hide();
	ForgotPassPage->Show();
	Layout();
}

void MainFrame::OnGeneratePassButtonClicked(wxCommandEvent& evt)
{
	std::string strongPassword = PasswordDirector::createStrongPassword();
	strongPassReadOnly->SetValue(strongPassword);
}

void MainFrame::OnMaskerButtonClicked(wxCommandEvent& evt)
{
	isPasswordHidden = !isPasswordHidden;
	passInputMaskerButton->SetLabel(isPasswordHidden ? "Show" : "Hide");

	long newStyle = 0;
	if (isPasswordHidden) {
		newStyle |= wxTE_PASSWORD;
	}

	wxTextCtrl* newBox = new wxTextCtrl(
		StartupPage,
		PasswordInputBox->GetId(),   // reuse ID
		PasswordInputBox->GetValue(),
		PasswordInputBox->GetPosition(),
		PasswordInputBox->GetSize(),
		newStyle
	);

	if (PasswordInputBox->GetContainingSizer()) {
		PasswordInputBox->GetContainingSizer()->Replace(PasswordInputBox, newBox);
	}

	// Destroy Old one
	PasswordInputBox->Destroy();
	PasswordInputBox = newBox;

	// Rebind events
	PasswordInputBox->Bind(wxEVT_TEXT, &MainFrame::OnPasswordTextChanged, this);

	StartupPage->Layout();
}

void MainFrame::OnCopyStrongPassClicked(wxCommandEvent& evt)
{
	wxString stringToCopy = strongPassReadOnly->GetValue();

	if (wxTheClipboard->Open()) {
		wxTheClipboard->SetData(new wxTextDataObject(stringToCopy));
		wxTheClipboard->Close();
		wxLogStatus(this, "Copied password to clipboard");

		// Clipboard timer set to 2 minutes before clearing
		clipboardTimer->Start(clipboardTimeoutMs, wxTIMER_ONE_SHOT);
	}
	else {
		wxLogError("Failed to open the clipboard.");
	}
}

void MainFrame::OnCardsSquareClicked(wxMouseEvent& evt)
{
	VaultPage->Hide();
	CardVaultPage->Show();
	Layout();
}

void MainFrame::OnLoginsSquareClicked(wxMouseEvent& evt)
{
	VaultPage->Hide();
	LoginsVaultPage->Show();
	Layout();
}

void MainFrame::OnBackFromCards(wxCommandEvent& evt)
{
	CardVaultPage->Hide();
	VaultPage->Show();
	Layout();
}

void MainFrame::OnBackFromLogins(wxCommandEvent& evt)
{
	LoginsVaultPage->Hide();
	VaultPage->Show();
	Layout();
}

void MainFrame::OnAddCardClicked(wxCommandEvent& evt)
{
	std::string type = cardTypeInputBox->GetValue().ToStdString();
	std::string number = cardNumberInputBox->GetValue().ToStdString();
	std::string expiry = cardExpiryInputBox->GetValue().ToStdString();
	std::string cvv = cardCvvInputBox->GetValue().ToStdString();

	if (type.empty() || number.empty() || expiry.empty() || cvv.empty()) {
		wxMessageBox("Please fill all fields before adding a card.", "Error");
		return;
	}

	UserData* u = UserSession::Instance().GetUserData();
	CardItem* newCard = new CardItem(type, number, expiry, cvv);
	u->pushCardItem(newCard);

	// Uppercase Temp Var for n/a N/A
	std::string nonExpiryCheck = expiry;
	std::transform(nonExpiryCheck.begin(), nonExpiryCheck.end(), nonExpiryCheck.begin(), ::toupper);

	// UserSession check expiry and format if it applies
	if (nonExpiryCheck != "N/A") {
		UserSession::Instance().checkCardExpiryDate(newCard->getId());
	}


	// Clear Inputs
	cardTypeInputBox->Clear();
	cardNumberInputBox->Clear();
	cardExpiryInputBox->Clear();
	cardCvvInputBox->Clear();

	UserStore::Instance().SaveToDatabase("userdata.db"); // Save DB
	RefreshCardVaultPage();
}

void MainFrame::OnAddLoginClicked(wxCommandEvent& evt)
{
	std::string sitename = loginSitenameInputBox->GetValue().ToStdString();
	std::string username = loginUsernameInputBox->GetValue().ToStdString();
	std::string password = loginPasswordInputBox->GetValue().ToStdString();

	if (sitename.empty() || username.empty() || password.empty()) {
		wxMessageBox("Please fill all fields before adding a login item.", "Error");
		return;
	}

	UserData* u = UserSession::Instance().GetUserData();
	LoginItem* newLogin = new LoginItem(sitename, username, password);
	u->pushLoginItem(newLogin);

	// Observer Pattern notifying all of weak password
	UserSession::Instance().checkItemPasswordStrength(newLogin->getId());

	// Clear Inputs
	loginSitenameInputBox->Clear();
	loginUsernameInputBox->Clear();
	loginPasswordInputBox->Clear();

	UserStore::Instance().SaveToDatabase("userdata.db"); // Save DB
	RefreshLoginsVaultPage();
}

void MainFrame::OnConfirmFp(wxCommandEvent& evt)
{
	std::string email = fpUsernameInputBox->GetValue().ToStdString();
	std::transform(email.begin(), email.end(), email.begin(), ::toupper);
	std::string newpass = fpNewPasswordInputBox->GetValue().ToStdString();
	std::string cnewpass = fpConfirmNewPasswordInputBox->GetValue().ToStdString();
	std::string fpa1 = fpAnswer1InputBox->GetValue().ToStdString();
	std::string fpa2 = fpAnswer2InputBox->GetValue().ToStdString();
	std::string fpa3 = fpAnswer3InputBox->GetValue().ToStdString();
	std::transform(fpa1.begin(), fpa1.end(), fpa1.begin(), ::toupper);
	std::transform(fpa2.begin(), fpa2.end(), fpa2.begin(), ::toupper);
	std::transform(fpa3.begin(), fpa3.end(), fpa3.begin(), ::toupper);

	UserData* userdata = UserStore::Instance().GetUserData(email);
	if (!userdata) {
		wxMessageBox("That email isn't registered!", "Password Recovery Failed");
		return;
	}

	// Chain of Responsibility: ANSWER QUESTIONS
	RecoveryHandler* h1 = new QuestionHandler(userdata->getA1());
	RecoveryHandler* h2 = new QuestionHandler(userdata->getA2());
	RecoveryHandler* h3 = new QuestionHandler(userdata->getA3());

	h1->setSuccessor(h2);
	h2->setSuccessor(h3);

	std::vector<std::string> userAnswers = { fpa1, fpa2, fpa3 };

	bool recovered = h1->handle(userAnswers, 0);

	if (recovered) {
		if (newpass == cnewpass && !newpass.empty()) {
			userdata->setPassword(newpass);

			fpUsernameInputBox->Clear();
			fpNewPasswordInputBox->Clear();
			fpConfirmNewPasswordInputBox->Clear();
			fpAnswer1InputBox->Clear();
			fpAnswer2InputBox->Clear();
			fpAnswer3InputBox->Clear();

			wxMessageBox("Password reset successfully!", "Password Recovery Successful");
		}
		else {
			wxMessageBox("New passwords do not match or are empty.", "Password Recovery Failed");
		}
	}
	else {
		wxMessageBox("Answers did not match.", "Password Recovery Failed");		
	}

	delete h1, h2, h3;
}

void MainFrame::OnBackFromFp(wxCommandEvent& evt)
{
	ForgotPassPage->Hide();
	StartupPage->Show();
	Layout();
}

void MainFrame::OnClipboardTimer(wxTimerEvent& evt)
{
	if (wxTheClipboard->Open()) {
		wxTheClipboard->Clear();   // Clear clipboard contents
		wxTheClipboard->Close();
		wxLogStatus(this, "Clipboard cleared after timeout");
	}
}

void MainFrame::OnUserActivity(wxEvent& evt)
{
	if (UserSession::Instance().isLoggedIn()) {
		inactivityTimer->Start(inactivityTimeoutMs, wxTIMER_ONE_SHOT);
	}
	evt.Skip();
}

void MainFrame::OnInactivityTimeout(wxTimerEvent& evt)
{
	if (UserSession::Instance().isLoggedIn()) {
		UserSession::Instance().EndSession();
		VaultPage->Hide(); 
		CardVaultPage->Hide(); 
		LoginsVaultPage->Hide(); 
		ForgotPassPage->Hide(); 
		StartupPage->Show();

		UserSession::Instance().detach(this); // Observer Pattern for Notifications

		Layout();
		wxMessageBox("You have been logged out due to inactivity.");
	}
}

void MainFrame::OnUserTextChanged(wxCommandEvent& evt) {
	std::string email = UsernameInputBox->GetValue().ToStdString();

	if (!UserStore::Instance().isValidEmail(email)) {
		SetFieldInvalid(UsernameInputBox, "Invalid email format");
		return;
	}
	SetFieldValid(UsernameInputBox);
}

void MainFrame::OnPasswordTextChanged(wxCommandEvent& evt)
{
	wxString str = evt.GetString();
	this->currentPasswordInput = str; 

	// wxLogStatus(wxString::Format("Current Password Input: %s", this->currentPasswordInput));
}


MainFrame::~MainFrame()
{
	
}