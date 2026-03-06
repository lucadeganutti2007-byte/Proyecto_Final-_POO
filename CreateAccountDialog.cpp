#include "CreateAccountDialog.h"

CreateAccountDialog::CreateAccountDialog(wxWindow* parent, const std::vector<std::string>& preguntasSeguridad)
	: CreateAccountDialogBase(parent)
{
	choiceCreatePregunta->Clear();
	for (size_t i = 0; i < preguntasSeguridad.size(); ++i) {
		choiceCreatePregunta->Append(preguntasSeguridad[i].c_str());
	}
	if (choiceCreatePregunta->GetCount() > 0) {
		choiceCreatePregunta->SetSelection(0);
	}
	
	txtCreateEmail->SetFocus();
}

wxString CreateAccountDialog::GetEmail() const { return txtCreateEmail->GetValue(); }
wxString CreateAccountDialog::GetPassword() const { return txtCreatePass->GetValue(); }
wxString CreateAccountDialog::GetNombre() const { return txtCreateNombre->GetValue(); }
int CreateAccountDialog::GetPreguntaSeguridadIndex() const { return choiceCreatePregunta->GetSelection(); }
wxString CreateAccountDialog::GetRespuestaSeguridad() const { return txtCreateRespuesta->GetValue(); }
