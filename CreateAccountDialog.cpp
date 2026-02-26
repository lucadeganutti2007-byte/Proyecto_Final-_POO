#include "CreateAccountDialog.h"

CreateAccountDialog::CreateAccountDialog(wxWindow* parent)
	: CreateAccountDialogBase(parent)
{
	txtCreateEmail->SetFocus();
}

wxString CreateAccountDialog::GetEmail() const { return txtCreateEmail->GetValue(); }
wxString CreateAccountDialog::GetPassword() const { return txtCreatePass->GetValue(); }
wxString CreateAccountDialog::GetNombre() const { return txtCreateNombre->GetValue(); }
