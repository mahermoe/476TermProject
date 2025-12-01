#pragma once
#include <wx/wx.h>
#include <string>
#include "UserSession.h"
#include "UserSession.h"
#include "NotificationObserver.h"
#include <cctype>
#include "RecoveryHandler.h"
#include "PasswordBuilder.h"
#include "IDataProxy.h"
#include <memory>
#include <wx/clipbrd.h>

class MainFrame : public wxFrame, public NotificationObserver
{
private:
	// Observer Parent Notify
	void notify(const std::string& message) override {
		wxMessageBox(message, "Notification");
	}

	bool isPasswordHidden = true;

	// Clipboard Timer
	wxTimer* clipboardTimer;
	int clipboardTimeoutMs = 120000;

	// Inactivity Timer
	wxTimer* inactivityTimer;
	int inactivityTimeoutMs = 120000;

	// Pages
	wxPanel* StartupPage;
	wxPanel* VaultPage;
	wxScrolledWindow* CardVaultPage;
	wxScrolledWindow* LoginsVaultPage;
	wxScrolledWindow* ForgotPassPage; // NEW

	// Vault Nav Buttons
	wxPanel* cardSquare;
	wxPanel* loginsSquare;

	// Buttons
	wxButton* loginButton; // Startup Page
	wxButton* logoutButton; // Vault Page
	wxButton* registerButton; // Startup Page
	wxButton* backButtonCards; // Cards Page
	wxButton* backButtonLogins; // Logins Page
	wxButton* addCardButton; // Cards Page
	wxButton* addLoginButton; // Logins Page
	wxButton* forgotPButton; // ForgotP Page
	wxButton* forgotPButtonConfirm; // ForgotP Page
	wxButton* backButtonFp; // ForgotP Page
	wxButton* generatePasswordButton; // Startup Page
	wxButton* passInputMaskerButton; // Startup Page
	wxButton* copyStrongPasswordButton; // Startup Page
	
	// Text Boxes for Input or Read-Only
	wxTextCtrl* UsernameInputBox;
	wxTextCtrl* PasswordInputBox;
	wxTextCtrl* Answer1InputBox;
	wxTextCtrl* Answer2InputBox;
	wxTextCtrl* Answer3InputBox;
	wxTextCtrl* strongPassReadOnly;

	wxTextCtrl* cardTypeInputBox;
	wxTextCtrl* cardNumberInputBox;
	wxTextCtrl* cardExpiryInputBox;
	wxTextCtrl* cardCvvInputBox;

	wxTextCtrl* loginSitenameInputBox;
	wxTextCtrl* loginUsernameInputBox;
	wxTextCtrl* loginPasswordInputBox;

	wxTextCtrl* fpUsernameInputBox;
	wxTextCtrl* fpNewPasswordInputBox;
	wxTextCtrl* fpConfirmNewPasswordInputBox;
	wxTextCtrl* fpAnswer1InputBox;
	wxTextCtrl* fpAnswer2InputBox;
	wxTextCtrl* fpAnswer3InputBox;
	

	// Current Textbox Input Variables
	std::string currentUsernameInput;
	std::string currentPasswordInput;
	std::string currentA1;
	std::string currentA2;
	std::string currentA3;

	// Sizer for Cards/Logins: Dynamically accessed
	wxFlexGridSizer* cardGridSizer;
	wxFlexGridSizer* loginsGridSizer;

	// UI Helpers
	void RefreshCardVaultPage();
	void RefreshLoginsVaultPage();
	wxPanel* CreateCardPanel(wxWindow* parent, const CardItem& card);
	wxPanel* CreateLoginsPanel(wxWindow* parent, const LoginItem& login);

	void SetFieldValid(wxTextCtrl* field);
	void SetFieldInvalid(wxTextCtrl* field, const wxString& message);

	// Button Event Functions
	void OnLoginButtonClicked(wxCommandEvent& evt);
	void OnLogoutButtonClicked(wxCommandEvent& evt);
	void OnRegisterButtonClicked(wxCommandEvent& evt);
	void OnForgotPassButtonClicked(wxCommandEvent& evt);
	void OnGeneratePassButtonClicked(wxCommandEvent& evt);
	void OnMaskerButtonClicked(wxCommandEvent& evt);
	void OnCopyStrongPassClicked(wxCommandEvent& evt);

	void OnCardsSquareClicked(wxMouseEvent& evt);
	void OnLoginsSquareClicked(wxMouseEvent& evt);

	void OnBackFromCards(wxCommandEvent& evt);
	void OnBackFromLogins(wxCommandEvent& evt);

	void OnAddCardClicked(wxCommandEvent& evt);
	void OnAddLoginClicked(wxCommandEvent& evt);

	void OnConfirmFp(wxCommandEvent& evt);
	void OnBackFromFp(wxCommandEvent& evt);

	void OnClipboardTimer(wxTimerEvent& evt);
	void OnUserActivity(wxEvent& evt);
	void OnInactivityTimeout(wxTimerEvent& evt);


	// Text Box Change Event Functions
	void OnUserTextChanged(wxCommandEvent& evt);
	void OnPasswordTextChanged(wxCommandEvent& evt);

	~MainFrame();
public:
	MainFrame(const wxString& title);
};

