#ifndef MAINFRAMEGUI_H
#define MAINFRAMEGUI_H

#include "GuiPrincipal.h"
#include "SistemaVentas.h"

class MainFrameGUI : public mainFrame
{
private:
	SistemaVentas* m_sistema;
	
	void ActualizarHeaderUsuario();
	
public:
	MainFrameGUI(wxWindow* parent, SistemaVentas* sistema);
	
protected:
	void OnLogoutClick(wxCommandEvent& event) override;
	void OnSaleClick(wxCommandEvent& event) override;
	void OnProductClick(wxCommandEvent& event) override;
	void OnUserClick(wxCommandEvent& event) override;
	void OnAdminClick(wxCommandEvent& event) override;
};

#endif
