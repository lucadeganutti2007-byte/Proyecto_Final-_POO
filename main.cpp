#include <wx/wx.h>

#include "SistemaVentas.h"
#include "LoginDialogGUI.h"
#include "MainFrameGUI.h"

class AppVentas : public wxApp
{
private:
	SistemaVentas m_sistema;
	
public:
	bool OnInit() override
	{
		
		m_sistema.CargarUsuarios();
		m_sistema.CargarProductos();
		m_sistema.CargarCategorias();
		m_sistema.CargarVentas();
		
		
		LoginDialogGUI dlg(NULL, &m_sistema);
		if (dlg.ShowModal() != wxID_OK)
		{
			return false;
		}
		
		
		MainFrameGUI* frame = new MainFrameGUI(NULL, &m_sistema);
		frame->Show(true);
		SetTopWindow(frame);
		return true;
	}
};
 
wxIMPLEMENT_APP(AppVentas);
