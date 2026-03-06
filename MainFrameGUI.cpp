#include "MainFrameGUI.h"
#include "LoginDialogGUI.h"
#include "ProductsDialogGUI.h"
#include "SalesDialogGUI.h"

#include <wx/msgdlg.h>
#include <wx/choicdlg.h>
#include <wx/textdlg.h>
#include <wx/listctrl.h>
#include <functional>

class UsersRolesDialog : public wxDialog
{
private:
	SistemaVentas* m_sistema;
	std::string m_emailUsuarioActual;
	std::function<void(void)> m_onRoleChanged;
	wxTextCtrl* m_txtBuscar;
	wxListCtrl* m_lstUsuarios;
	wxChoice* m_choiceAccion;
	
	static std::string ToLowerSimple(const std::string& s)
	{
		std::string out = s;
		for (size_t i = 0; i < out.size(); ++i)
		{
			char c = out[i];
			if (c >= 'A' && c <= 'Z')
			{
				out[i] = c + ('a' - 'A');
			}
		}
		return out;
	}
	
	static bool ContainsCaseInsensitive(const std::string& text, const std::string& filter)
	{
		if (filter.size() == 0) return true;
		return ToLowerSimple(text).find(ToLowerSimple(filter)) != std::string::npos;
	}
	
	void CargarUsuarios(const std::string& filtro = "")
	{
		m_lstUsuarios->DeleteAllItems();
		const std::vector<Usuario>& usuarios = m_sistema->VerUsuarios();
		std::string filtroLimpio = filtro;
		for (size_t i = 0; i < usuarios.size(); ++i)
		{
			const Usuario& u = usuarios[i];
			if (!ContainsCaseInsensitive(u.VerNombre(), filtroLimpio) &&
				!ContainsCaseInsensitive(u.VerEmail(), filtroLimpio))
			{
				continue;
			}
			std::string nombreMostrado = u.VerNombre();
			if (u.VerEmail() == m_emailUsuarioActual)
			{
				nombreMostrado += " (actual)";
			}
			long row = m_lstUsuarios->InsertItem(m_lstUsuarios->GetItemCount(), nombreMostrado);
			m_lstUsuarios->SetItem(row, 1, u.VerEmail());
			m_lstUsuarios->SetItem(row, 2, u.EsAdmin() ? "admin" : "user");
		}
	}
	
	void OnBuscarClick(wxCommandEvent& event)
	{
		CargarUsuarios(m_txtBuscar->GetValue().ToStdString());
	}
	
	void OnBuscarEnter(wxCommandEvent& event)
	{
		CargarUsuarios(m_txtBuscar->GetValue().ToStdString());
	}
	
	void OnLimpiarClick(wxCommandEvent& event)
	{
		m_txtBuscar->SetValue("");
		CargarUsuarios("");
	}
	
	void OnAceptarClick(wxCommandEvent& event)
	{
		if (AplicarCambio())
		{
			EndModal(wxID_OK);
		}
	}
	
	void OnCancelarClick(wxCommandEvent& event)
	{
		EndModal(wxID_CANCEL);
	}
	
public:
	UsersRolesDialog(wxWindow* parent,
					 SistemaVentas* sistema,
					 const std::string& emailUsuarioActual,
					 const std::function<void(void)>& onRoleChanged)
		: wxDialog(parent,
				   wxID_ANY,
				   "Gestion de usuarios",
				   wxDefaultPosition,
				   wxSize(780, 480),
				   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
		m_sistema(sistema),
		m_emailUsuarioActual(emailUsuarioActual),
		m_onRoleChanged(onRoleChanged),
		m_txtBuscar(NULL),
		m_lstUsuarios(NULL),
		m_choiceAccion(NULL)
	{
		wxBoxSizer* sMain = new wxBoxSizer(wxVERTICAL);
		
		wxBoxSizer* sBuscar = new wxBoxSizer(wxHORIZONTAL);
		sBuscar->Add(new wxStaticText(this, wxID_ANY, "Buscar (nombre o email):"),
					 0,
					 wxALL | wxALIGN_CENTER_VERTICAL,
					 6);
		m_txtBuscar = new wxTextCtrl(this, wxID_ANY, "", wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER);
		sBuscar->Add(m_txtBuscar, 1, wxALL | wxEXPAND, 4);
		wxButton* btnBuscar = new wxButton(this, wxID_ANY, "Buscar");
		sBuscar->Add(btnBuscar, 0, wxALL, 4);
		wxButton* btnLimpiar = new wxButton(this, wxID_ANY, "Limpiar");
		sBuscar->Add(btnLimpiar, 0, wxALL, 4);
		sMain->Add(sBuscar, 0, wxLEFT | wxRIGHT | wxTOP | wxEXPAND, 8);
		
		wxStaticText* lblInfo = new wxStaticText(this, wxID_ANY, "Selecciona usuario y accion de rol");
		sMain->Add(lblInfo, 0, wxALL, 8);
		
		m_lstUsuarios = new wxListCtrl(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxLC_SINGLE_SEL);
		m_lstUsuarios->InsertColumn(0, "Nombre");
		m_lstUsuarios->InsertColumn(1, "Email");
		m_lstUsuarios->InsertColumn(2, "Rol");
		m_lstUsuarios->SetColumnWidth(0, 190);
		m_lstUsuarios->SetColumnWidth(1, 360);
		m_lstUsuarios->SetColumnWidth(2, 100);
		sMain->Add(m_lstUsuarios, 1, wxLEFT | wxRIGHT | wxBOTTOM | wxEXPAND, 8);
		
		wxBoxSizer* sAccion = new wxBoxSizer(wxHORIZONTAL);
		sAccion->Add(new wxStaticText(this, wxID_ANY, "Accion:"), 0, wxALL | wxALIGN_CENTER_VERTICAL, 6);
		m_choiceAccion = new wxChoice(this, wxID_ANY);
		m_choiceAccion->Append("Dar admin");
		m_choiceAccion->Append("Quitar admin");
		m_choiceAccion->SetSelection(0);
		sAccion->Add(m_choiceAccion, 0, wxALL, 4);
		sMain->Add(sAccion, 0, wxLEFT | wxRIGHT | wxBOTTOM, 8);
		
		wxStdDialogButtonSizer* sBtns = new wxStdDialogButtonSizer();
		wxButton* btnOk = new wxButton(this, wxID_OK, "Aceptar");
		wxButton* btnCancel = new wxButton(this, wxID_CANCEL, "Cancelar");
		sBtns->AddButton(btnOk);
		sBtns->AddButton(btnCancel);
		sBtns->Realize();
		sMain->Add(sBtns, 0, wxLEFT | wxRIGHT | wxBOTTOM | wxALIGN_RIGHT, 8);
		
		SetSizer(sMain);
		Layout();
		CentreOnParent();
		
		CargarUsuarios();
		btnBuscar->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(UsersRolesDialog::OnBuscarClick), NULL, this);
		m_txtBuscar->Connect(wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler(UsersRolesDialog::OnBuscarEnter), NULL, this);
		btnLimpiar->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(UsersRolesDialog::OnLimpiarClick), NULL, this);
		
		btnOk->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(UsersRolesDialog::OnAceptarClick), NULL, this);
		btnCancel->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(UsersRolesDialog::OnCancelarClick), NULL, this);
	}
	
	bool AplicarCambio()
	{
		long sel = m_lstUsuarios->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
		if (sel == -1)
		{
			wxMessageBox("Selecciona un usuario.", "Usuarios", wxOK | wxICON_WARNING, this);
			return false;
		}
		
		std::string emailObjetivo = m_lstUsuarios->GetItemText(sel, 1).ToStdString();
		bool darAdmin = (m_choiceAccion->GetSelection() == 0);
		
		bool ok = m_sistema->CambiarRolAdmin(emailObjetivo, darAdmin, "");
		if (!ok)
		{
			wxMessageBox("No se pudo cambiar el rol (intento de dejar el sistema sin admin o usuario invalido).",
						 "Usuarios", wxOK | wxICON_ERROR, this);
			return false;
		}
		
		CargarUsuarios(m_txtBuscar->GetValue().ToStdString());
		if (emailObjetivo == m_emailUsuarioActual && m_onRoleChanged)
		{
			m_onRoleChanged();
		}
		
		return true;
	}
};

MainFrameGUI::MainFrameGUI(wxWindow* parent, SistemaVentas* sistema)
	: mainFrame(parent), m_sistema(sistema)
{
	ActualizarHeaderUsuario();
}

void MainFrameGUI::ActualizarHeaderUsuario()
{
	std::string txt = "Sin sesion";
	
	if (!m_sistema->HayUsuarioLogueado())
	{
		lblUser->SetLabel(txt.c_str());
		Layout();
		Refresh();
		Update();
		return;
	}
	
	const Usuario* u = m_sistema->VerUsuarioActual();
	if (u == NULL)
	{
		lblUser->SetLabel(txt.c_str());
		Layout();
		Refresh();
		Update();
		return;
	}
	std::string rol = (u->EsAdmin() ? "admin" : "user");
	txt = u->VerNombre() + " <" + u->VerEmail() + "> (" + rol + ")";
	
	lblUser->SetLabel(txt.c_str());
	Layout();
	Refresh();
	Update();
}

void MainFrameGUI::OnLogoutClick(wxCommandEvent& event)
{
	int r = wxMessageBox("Cerrar sesion?", "Logout", wxYES_NO | wxICON_QUESTION, this);
	if (r != wxYES) return;
	
	m_sistema->Logout();
	
	
	Hide();
	
	LoginDialogGUI dlg(this, m_sistema);
	if (dlg.ShowModal() == wxID_OK)
	{
		ActualizarHeaderUsuario();
		Show();
		return;
	}
	
	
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

void MainFrameGUI::OnUserClick(wxCommandEvent& event)
{
	if (!m_sistema->UsuarioActualEsAdmin())
	{
		wxTextEntryDialog dlgClave(this,
							   "Ingresa clave maestra para acceder a gestion de usuarios:",
							   "Permiso requerido",
							   "",
							   wxOK | wxCANCEL | wxTE_PASSWORD);
		if (dlgClave.ShowModal() != wxID_OK)
		{
			return;
		}
		
		std::string claveMaestra = dlgClave.GetValue().ToStdString();
		const Usuario* actual = m_sistema->VerUsuarioActual();
		if (actual == NULL)
		{
			wxMessageBox("No hay sesion activa.", "Usuarios", wxOK | wxICON_ERROR, this);
			return;
		}
		
		bool promovido = m_sistema->CambiarRolAdmin(actual->VerEmail(), true, claveMaestra);
		if (!promovido)
		{
			wxMessageBox("Clave maestra incorrecta.", "Usuarios", wxOK | wxICON_ERROR, this);
			return;
		}
		
		ActualizarHeaderUsuario();
		wxMessageBox("Ahora tenes permisos de admin.", "Usuarios", wxOK | wxICON_INFORMATION, this);
	}
	
	std::string emailActual = "";
	const Usuario* actual = m_sistema->VerUsuarioActual();
	if (actual != NULL)
	{
		emailActual = actual->VerEmail();
	}
	UsersRolesDialog dlg(this, m_sistema, emailActual, [this](){
		ActualizarHeaderUsuario();
	});
	if (dlg.ShowModal() != wxID_OK)
	{
		return;
	}
	
	ActualizarHeaderUsuario();
	wxMessageBox("Rol actualizado correctamente.", "Usuarios", wxOK | wxICON_INFORMATION, this);
}
