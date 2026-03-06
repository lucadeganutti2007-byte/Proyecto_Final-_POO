#ifndef PRODUCTSDIALOGGUI_H
#define PRODUCTSDIALOGGUI_H

#include "GuiPrincipal.h"
#include "SistemaVentas.h"
#include "Producto.h"

#include <string>
#include <vector>

class ProductsDialogGUI : public ProductsDialog
{
private:
	SistemaVentas* m_sistema;
	std::string m_filtro;
	
	void ConfigurarLista();
	void ConfigurarListaVariantes();
	void CargarLista(const std::vector<Producto>& productos);
	void CargarListaVariantes(const Producto& producto);
	void Refrescar();
	
	int BuscarIndexPorCodigo(const std::vector<Producto>& v, const std::string& codigo) const;
	bool ObtenerCodigoSeleccionado(std::string& codigo) const;
	bool ObtenerSkuVarianteSeleccionada(std::string& sku) const;
	bool SolicitarClaveMaestra(std::string& claveMaestra);
	
	void ActualizarPanelLateral();
	
	void OnListSelected(wxListEvent& event);
	void OnAgregarVarianteClick(wxCommandEvent& event);
	void OnEditarVarianteClick(wxCommandEvent& event);
	void OnQuitarVarianteClick(wxCommandEvent& event);
	void OnRestaStockClick(wxCommandEvent& event);
	
public:
	ProductsDialogGUI(wxWindow* parent, SistemaVentas* sistema);
	
protected:
	void OnFilterClick(wxCommandEvent& event) override;
	void OnAgregarClick(wxCommandEvent& event) override;
	void OnEditarClick(wxCommandEvent& event) override;
	void OnEliminarClick(wxCommandEvent& event) override;
	void OnSumaClick(wxCommandEvent& event) override;
};

#endif
