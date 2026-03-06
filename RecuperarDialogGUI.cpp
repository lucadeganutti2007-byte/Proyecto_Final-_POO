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
		wxMessageBox("Ingresa tu email.", "Faltan datos",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	std::string pregunta;
	std::string codigoGenerado;
	if (!m_sistema->SolicitarRecuperacionPassword(email, pregunta, codigoGenerado))
	{
		wxMessageBox("No se pudo iniciar la recuperacion (email inexistente o sin seguridad configurada).",
					 "Recuperar", wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxMessageBox(wxString::Format("Codigo generado: %s", codigoGenerado.c_str()),
				 "Recuperar", wxOK | wxICON_INFORMATION, this);
	
	wxTextEntryDialog dlgCodigo(this, "Ingresa el codigo (3 letras + 2 numeros):", "Recuperar", "", wxOK | wxCANCEL);
	if (dlgCodigo.ShowModal() != wxID_OK) return;
	
	std::string codigo = dlgCodigo.GetValue().ToStdString();
	if (codigo.size() == 0)
	{
		wxMessageBox("El codigo no puede estar vacio.", "Error",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	if (!m_sistema->ValidarCodigoRecuperacion(email, codigo))
	{
		wxMessageBox("Codigo incorrecto.", "Recuperar",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxTextEntryDialog dlgRespuesta(this,
							   wxString::Format("Pregunta de seguridad:\n%s\n\nRespuesta:", pregunta.c_str()),
							   "Recuperar",
							   "",
							   wxOK | wxCANCEL);
	if (dlgRespuesta.ShowModal() != wxID_OK) return;
	
	std::string respuesta = dlgRespuesta.GetValue().ToStdString();
	if (respuesta.size() == 0)
	{
		wxMessageBox("La respuesta no puede estar vacia.", "Error",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	
	if (!m_sistema->ValidarDesafioRecuperacion(email, codigo, respuesta))
	{
		wxMessageBox("Codigo o respuesta incorrectos.", "Recuperar",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxTextEntryDialog dlgNueva(this, "Ingresa la nueva contrasena:", "Recuperar", "",
							   wxOK | wxCANCEL | wxTE_PASSWORD);
	if (dlgNueva.ShowModal() != wxID_OK) return;
	
	std::string nueva = dlgNueva.GetValue().ToStdString();
	if (nueva.size() == 0)
	{
		wxMessageBox("La contrasena no puede estar vacia.", "Error",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	bool ok = m_sistema->ConfirmarRecuperacionPassword(email, codigo, respuesta, nueva);
	
	if (!ok)
	{
		wxMessageBox("No se pudo recuperar (codigo o respuesta incorrectos).",
					 "Recuperar", wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxMessageBox("Contrasena actualizada. Volve al login.",
				 "Recuperar", wxOK | wxICON_INFORMATION, this);
	
	EndModal(wxID_OK);
}

void RecuperarDialogGUI::OnVolverClick(wxCommandEvent& event)
{
	EndModal(wxID_CANCEL);
}
