#include "MainFrameGUI.h"
#include "LoginDialogGUI.h"
#include "ProductsDialogGUI.h"
#include "SalesDialogGUI.h"

#include <wx/msgdlg.h>

MainFrameGUI::MainFrameGUI(wxWindow* parent, SistemaVentas* sistema)
	: mainFrame(parent), m_sistema(sistema)
{
	ActualizarHeaderUsuario();
}

void MainFrameGUI::ActualizarHeaderUsuario()
{
	if (!m_sistema->HayUsuarioLogueado())
	{
		lblUser->SetLabel("Sin sesión");
		return;
	}
	
	Usuario u = m_sistema->VerUsuarioActual();
	std::string rol = (u.EsAdmin() ? "admin" : "user");
	std::string txt = u.VerNombre() + " (" + rol + ")";
	
	lblUser->SetLabel(txt);
}

void MainFrameGUI::OnLogoutClick(wxCommandEvent& event)
{
	int r = wxMessageBox("¿Cerrar sesión?", "Logout", wxYES_NO | wxICON_QUESTION, this);
	if (r != wxYES) return;
	
	m_sistema->Logout();
	
	// Re-login sin cerrar la app
	Hide();
	
	LoginDialogGUI dlg(this, m_sistema);
	if (dlg.ShowModal() == wxID_OK)
	{
		ActualizarHeaderUsuario();
		Show();
		return;
	}
	
	// Si canceló login, cerramos la app
	Destroy();
}

void MainFrameGUI::OnSaleClick(wxCommandEvent& event)
{
	SalesDialogGUI dlg(this, m_sistema);
	dlg.ShowModal();
}

void MainFrameGUI::OnProductClick(wxCommandEvent& event)
{
	ProductsDialogGUI dlg(this, m_sistema);
	dlg.ShowModal();
}

void MainFrameGUI::OnAdminClick(wxCommandEvent& event)
{
	ProductsDialogGUI dlg(this, m_sistema);
	dlg.ShowModal();
}

void MainFrameGUI::OnUserClick(wxCommandEvent& event)
{
	wxMessageBox("Gestión de usuarios: pendiente (ya tenés Crear cuenta en el login).",
				 "Usuarios", wxOK | wxICON_INFORMATION, this);
}
