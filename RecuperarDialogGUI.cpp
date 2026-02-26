#include "RecuperarDialogGUI.h"
#include <wx/msgdlg.h>
#include <wx/textdlg.h>

RecuperarDialogGUI::RecuperarDialogGUI(wxWindow* parent, SistemaVentas* sistema)
	: recuperarDialog(parent), m_sistema(sistema)
{
	txtEmail->SetFocus();
}

void RecuperarDialogGUI::PrefillEmail(const wxString& email)
{
	txtEmail->SetValue(email);
}

void RecuperarDialogGUI::OnEnviarClick(wxCommandEvent& event)
{
	std::string email = txtEmail->GetValue().ToStdString();
	
	if (email.size() == 0)
	{
		wxMessageBox("Ingresá tu email.", "Faltan datos",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	// Tu sistema usa "123" como código maestro simulado
	wxMessageBox("Código enviado (simulado): 123", "Recuperar",
				 wxOK | wxICON_INFORMATION, this);
	
	wxTextEntryDialog dlgCodigo(this, "Ingresá el código:", "Recuperar", "", wxOK | wxCANCEL);
	if (dlgCodigo.ShowModal() != wxID_OK) return;
	
	std::string codigo = dlgCodigo.GetValue().ToStdString();
	if (codigo.size() == 0)
	{
		wxMessageBox("El código no puede estar vacío.", "Error",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxTextEntryDialog dlgNueva(this, "Ingresá la nueva contraseña:", "Recuperar", "",
							   wxOK | wxCANCEL | wxTE_PASSWORD);
	if (dlgNueva.ShowModal() != wxID_OK) return;
	
	std::string nueva = dlgNueva.GetValue().ToStdString();
	if (nueva.size() == 0)
	{
		wxMessageBox("La contraseña no puede estar vacía.", "Error",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	bool ok = m_sistema->RecuperarPassword(email, codigo, nueva);
	
	if (!ok)
	{
		wxMessageBox("No se pudo recuperar (email inexistente o código incorrecto).",
					 "Recuperar", wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxMessageBox("Contraseña actualizada. Volvé al login.",
				 "Recuperar", wxOK | wxICON_INFORMATION, this);
	
	EndModal(wxID_OK);
}

void RecuperarDialogGUI::OnVolverClick(wxCommandEvent& event)
{
	EndModal(wxID_CANCEL);
}
