#include "LoginDialogGUI.h"
#include "RecuperarDialogGUI.h"
#include "CreateAccountDialog.h"

#include <wx/msgdlg.h>

LoginDialogGUI::LoginDialogGUI(wxWindow* parent, SistemaVentas* sistema)
	: LoginDialog(parent), m_sistema(sistema)
{
	
	txtMail->SetFocus();
	
	m_passVisible = false;
}

void LoginDialogGUI::OnLoginClick(wxCommandEvent& event)
{
	wxString emailWx = txtMail->GetValue();
	wxString passWx  = txtPass->GetValue();
	
	std::string email = emailWx.ToStdString();
	std::string pass  = passWx.ToStdString();
	
	if (email.size() == 0 || pass.size() == 0)
	{
		wxMessageBox("Completa email y contrasena.", "Faltan datos",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	bool ok = m_sistema->Login(email, pass);
	
	if (ok)
	{
		EndModal(wxID_OK);
		return;
	}
	
	wxMessageBox("Email o contrasena incorrectos.", "Login",
				 wxOK | wxICON_ERROR, this);
	
	txtPass->SetValue("");
	txtPass->SetFocus();
}

void LoginDialogGUI::OnVerPassClick(wxCommandEvent& event)
{
	
	wxString valor = txtPass->GetValue();
	
	
	long pos = txtPass->GetInsertionPoint();
	
	
	m_passVisible = !m_passVisible;
	
	
	long style = wxTE_LEFT;
	if (m_passVisible == false)
	{
		style = style | wxTE_PASSWORD;
	}
	
	
	wxWindow* parent = txtPass->GetParent();
	wxSizer* sizer = txtPass->GetContainingSizer();
	if (sizer == NULL)
	{
		return;
	}
	
	
	sizer->Detach(txtPass);
	txtPass->Destroy();
	txtPass = NULL;
	
	
	txtPass = new wxTextCtrl(parent, wxID_ANY, valor, wxDefaultPosition, wxDefaultSize, style);
	
	
	
	sizer->Insert(0, txtPass, 1, wxEXPAND | wxALL, 2);
	
	
	parent->Layout();
	this->Layout();
	
	
	txtPass->SetFocus();
	txtPass->SetInsertionPoint(pos);
	
	if (m_passVisible)
		btnVerPass->SetLabel("Ocultar");
	else
		btnVerPass->SetLabel("Mostrar");
}

void LoginDialogGUI::OnRecuperarClick(wxCommandEvent& event)
{
	RecuperarDialogGUI dlg(this, m_sistema);
	dlg.PrefillEmail(txtMail->GetValue());
	dlg.ShowModal();
}

void LoginDialogGUI::OnCreateClick(wxCommandEvent& event)
{
	CreateAccountDialog dlg(this, m_sistema->VerPreguntasSeguridad());
	
	if (dlg.ShowModal() != wxID_OK)
	{
		return;
	}
	
	std::string email  = dlg.GetEmail().ToStdString();
	std::string pass   = dlg.GetPassword().ToStdString();
	std::string nombre = dlg.GetNombre().ToStdString();
	int preguntaIdx = dlg.GetPreguntaSeguridadIndex();
	std::string respuestaSeguridad = dlg.GetRespuestaSeguridad().ToStdString();
	
	if (email.size() == 0 || pass.size() == 0 || nombre.size() == 0)
	{
		wxMessageBox("Completa Email, Contrasena y Nombre.", "Faltan datos",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	if (preguntaIdx < 0)
	{
		wxMessageBox("Selecciona una pregunta de seguridad.", "Faltan datos",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	if (respuestaSeguridad.size() == 0)
	{
		wxMessageBox("Ingresa una respuesta de seguridad (1 palabra).", "Faltan datos",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	bool ok = m_sistema->RegistrarUsuario(email,
										 pass,
										 nombre,
										 preguntaIdx,
										 respuestaSeguridad);
	
	if (!ok)
	{
		wxMessageBox("No se pudo crear la cuenta (email repetido o respuesta invalida).",
					 "Crear cuenta", wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxMessageBox("Cuenta creada. Ahora podes iniciar sesion.",
				 "Crear cuenta", wxOK | wxICON_INFORMATION, this);
	
	
	txtMail->SetValue(dlg.GetEmail());
	txtPass->SetValue("");
	txtPass->SetFocus();
}
