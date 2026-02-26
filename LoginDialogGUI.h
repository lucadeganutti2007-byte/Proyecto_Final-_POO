#ifndef LOGINDIALOGGUI_H
#define LOGINDIALOGGUI_H

#include "GuiPrincipal.h"
#include "SistemaVentas.h"

class LoginDialogGUI : public LoginDialog
{
private:
	SistemaVentas* m_sistema;
	bool m_passVisible;
	
public:
	LoginDialogGUI(wxWindow* parent, SistemaVentas* sistema);
	
protected:
	void OnLoginClick(wxCommandEvent& event) override;
	void OnRecuperarClick(wxCommandEvent& event) override;
	void OnCreateClick(wxCommandEvent& event) override;
	void OnVerPassClick(wxCommandEvent& event) override;
};

#endif
