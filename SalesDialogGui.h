#ifndef SALESDIALOGGUI_H
#define SALESDIALOGGUI_H

#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/notebook.h>
#include <wx/spinctrl.h>
#include <wx/choice.h>

#include "GuiPrincipal.h"
#include "SistemaVentas.h"
#include "Producto.h"
#include "LineaVenta.h"

class SalesDialogGUI : public SalesDialogBase
{
private:
	SistemaVentas* m_sistema;
	
	std::string m_filtro;
	std::string m_codigoProductoSeleccionado;
	
	void ConfigurarListas();
	void RefrescarProductos();
	void RefrescarSelectorVariantes();
	void RefrescarTallesPorColor();
	void RefrescarCarrito();
	void RefrescarHistorialDesdeArchivo();
	
	bool ObtenerCodigoSeleccionadoProductos(std::string& codigo) const;
	bool ObtenerSeleccionVariante(std::string& codigoProducto, std::string& skuVariante) const;
	
public:
	SalesDialogGUI(wxWindow* parent, SistemaVentas* sistema);
};

#endif
