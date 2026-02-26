#ifndef CREATEACCOUNTDIALOG_H
#define CREATEACCOUNTDIALOG_H

#include "GuiPrincipal.h"

class CreateAccountDialog : public CreateAccountDialogBase
{
private:
public:
	CreateAccountDialog(wxWindow* parent);
	
	wxString GetEmail() const;
	wxString GetPassword() const;
	wxString GetNombre() const;
};

#endif
