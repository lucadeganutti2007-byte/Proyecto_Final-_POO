#include "LoginDialogGUI.h"
#include "RecuperarDialogGUI.h"
#include "CreateAccountDialog.h"

#include <wx/msgdlg.h>

LoginDialogGUI::LoginDialogGUI(wxWindow* parent, SistemaVentas* sistema)
	: LoginDialog(parent), m_sistema(sistema)
{
	// Mejor UX: cursor en email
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
		wxMessageBox("Completá email y contraseña.", "Faltan datos",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	bool ok = m_sistema->Login(email, pass);
	
	if (ok)
	{
		EndModal(wxID_OK);
		return;
	}
	
	wxMessageBox("Email o contraseña incorrectos.", "Login",
				 wxOK | wxICON_ERROR, this);
	
	txtPass->SetValue("");
	txtPass->SetFocus();
}

void LoginDialogGUI::OnVerPassClick(wxCommandEvent& event)
{
	// Guardamos el texto actual
	wxString valor = txtPass->GetValue();
	
	// Guardamos posición del cursor (para que no moleste)
	long pos = txtPass->GetInsertionPoint();
	
	// Alternamos estado
	m_passVisible = !m_passVisible;
	
	// Estilo: visible u oculto
	long style = wxTE_LEFT;
	if (m_passVisible == false)
	{
		style = style | wxTE_PASSWORD;
	}
	
	// Guardamos el parent y el sizer donde está
	wxWindow* parent = txtPass->GetParent();
	wxSizer* sizer = txtPass->GetContainingSizer();
	if (sizer == NULL)
	{
		return;
	}
	
	// Sacamos el txtPass viejo del sizer y lo destruimos
	sizer->Detach(txtPass);
	txtPass->Destroy();
	txtPass = NULL;
	
	// Creamos un txtPass nuevo con el estilo correcto
	txtPass = new wxTextCtrl(parent, wxID_ANY, valor, wxDefaultPosition, wxDefaultSize, style);
	
	// Lo volvemos a insertar como primer item del sizer (posición 0),
	// porque el sizer tiene [txtPass][btnVerPass]
	sizer->Insert(0, txtPass, 1, wxEXPAND | wxALL, 2);
	
	// Reacomodar layout
	parent->Layout();
	this->Layout();
	
	// Restaurar foco y cursor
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
	CreateAccountDialog dlg(this);
	
	if (dlg.ShowModal() != wxID_OK)
	{
		return;
	}
	
	std::string email  = dlg.GetEmail().ToStdString();
	std::string pass   = dlg.GetPassword().ToStdString();
	std::string nombre = dlg.GetNombre().ToStdString();
	
	if (email.size() == 0 || pass.size() == 0 || nombre.size() == 0)
	{
		wxMessageBox("Completá Email, Contraseña y Nombre.", "Faltan datos",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	bool ok = m_sistema->RegistrarUsuario(email, pass, nombre);
	
	if (!ok)
	{
		wxMessageBox("No se pudo crear la cuenta (puede que el email ya exista).",
					 "Crear cuenta", wxOK | wxICON_ERROR, this);
		return;
	}
	
	wxMessageBox("Cuenta creada. Ahora podés iniciar sesión.",
				 "Crear cuenta", wxOK | wxICON_INFORMATION, this);
	
	// autocompleto el email y dejo listo para loguear
	txtMail->SetValue(dlg.GetEmail());
	txtPass->SetValue("");
	txtPass->SetFocus();
}
