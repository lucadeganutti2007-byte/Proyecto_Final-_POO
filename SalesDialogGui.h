#ifndef SALESDIALOGGUI_H
#define SALESDIALOGGUI_H

#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/notebook.h>
#include <wx/spinctrl.h>
#include <wx/choice.h>
#include <vector>

#include "GuiPrincipal.h"
#include "SistemaVentas.h"
#include "Producto.h"
#include "LineaVenta.h"
#include "Venta.h"

class SalesDialogGUI : public SalesDialogBase
{
private:
	SistemaVentas* m_sistema;
	
	std::string m_filtro;
	std::string m_codigoProductoSeleccionado;
	std::vector<Venta> m_ventasFiltradas;
	
	wxTextCtrl* m_txtFiltroVentas;
	wxTextCtrl* m_txtFechaDesde;
	wxTextCtrl* m_txtFechaHasta;
	wxButton* m_btnAplicarFiltroVentas;
	wxButton* m_btnLimpiarFiltroVentas;
	wxButton* m_btnVerDetalleVenta;
	
	wxStaticText* m_lblVentasFiltradas;
	wxStaticText* m_lblLineasFiltradas;
	wxStaticText* m_lblUnidadesFiltradas;
	wxStaticText* m_lblTotalCobradoFiltrado;
	wxStaticText* m_lblTotalCostoFiltrado;
	wxStaticText* m_lblTotalGananciaFiltrado;
	wxStaticText* m_lblPromedioCobradoFiltrado;
	wxStaticText* m_lblPromedioCostoFiltrado;
	wxStaticText* m_lblPromedioGananciaFiltrado;
	
	wxStaticText* m_lblTotalCobradoCarrito;
	wxStaticText* m_lblTotalCostoCarrito;
	
	void ConfigurarListas();
	void ConstruirPanelAnalitica();
	void RefrescarProductos();
	void RefrescarSelectorVariantes();
	void RefrescarTallesPorColor();
	void RefrescarCarrito();
	void RefrescarHistorial();
	void ActualizarResumenFiltrado();
	
	bool ObtenerCodigoSeleccionadoProductos(std::string& codigo) const;
	bool ObtenerSeleccionVariante(std::string& codigoProducto, std::string& skuVariante) const;
	bool ObtenerNumeroVentaSeleccionada(int& numeroVenta) const;
	void MostrarDetalleVentaSeleccionada();
	void OnFiltrarProductosClick(wxCommandEvent& event);
	void OnFiltrarProductosEnter(wxCommandEvent& event);
	void OnProductoSeleccionado(wxListEvent& event);
	void OnColorSeleccionado(wxCommandEvent& event);
	void OnTalleSeleccionado(wxCommandEvent& event);
	void OnAgregarCarritoClick(wxCommandEvent& event);
	void OnCancelarVentaClick(wxCommandEvent& event);
	void OnFinalizarCompraClick(wxCommandEvent& event);
	void OnRefrescarHistorialClick(wxCommandEvent& event);
	void OnAplicarFiltroVentasClick(wxCommandEvent& event);
	void OnLimpiarFiltroVentasClick(wxCommandEvent& event);
	void OnFechaDesdeEnter(wxCommandEvent& event);
	void OnFechaHastaEnter(wxCommandEvent& event);
	void OnFiltroVentasEnter(wxCommandEvent& event);
	void OnVerDetalleVentaClick(wxCommandEvent& event);
	void OnHistorialActivado(wxListEvent& event);
	void OnEliminarVentaClick(wxCommandEvent& event);
	
public:
	SalesDialogGUI(wxWindow* parent, SistemaVentas* sistema);
};

#endif
