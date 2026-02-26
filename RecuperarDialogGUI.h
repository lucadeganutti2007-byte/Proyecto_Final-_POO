#ifndef RECUPERARDIALOGGUI_H
#define RECUPERARDIALOGGUI_H

#include "GuiPrincipal.h"
#include "SistemaVentas.h"

class RecuperarDialogGUI : public recuperarDialog
{
private:
	SistemaVentas* m_sistema;
	
public:
	RecuperarDialogGUI(wxWindow* parent, SistemaVentas* sistema);
	
	void PrefillEmail(const wxString& email);
	
protected:
	void OnEnviarClick(wxCommandEvent& event) override;
	void OnVolverClick(wxCommandEvent& event) override;
};

#endif
