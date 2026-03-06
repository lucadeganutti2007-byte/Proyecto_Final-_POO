#ifndef CREATEACCOUNTDIALOG_H
#define CREATEACCOUNTDIALOG_H

#include "GuiPrincipal.h"
#include <vector>
#include <string>

class CreateAccountDialog : public CreateAccountDialogBase
{
private:
public:
	CreateAccountDialog(wxWindow* parent, const std::vector<std::string>& preguntasSeguridad);
	
	wxString GetEmail() const;
	wxString GetPassword() const;
	wxString GetNombre() const;
	int GetPreguntaSeguridadIndex() const;
	wxString GetRespuestaSeguridad() const;
};

#endif
