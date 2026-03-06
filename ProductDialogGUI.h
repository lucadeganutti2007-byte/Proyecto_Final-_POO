#ifndef PRODUCTDIALOGGUI_H
#define PRODUCTDIALOGGUI_H

#include "GuiPrincipal.h"
#include "SistemaVentas.h"
#include "Producto.h"
#include <vector>
#include <string>

class ProductDialogGUI : public ProductDialog
{
private:
	SistemaVentas* m_sistema;
	bool m_edicion;
	Producto m_original;
	std::string m_claveMaestraSesion;
	bool m_huboCambiosCatalogo;
	
	std::vector<ProductVariant> m_variantesTrabajo;
	
	bool ParseFloat(const wxString& s, float& out) const;
	bool ParseInt(const wxString& s, int& out) const;
	
	void ConfigurarFormularioCatalogoPro();
	void ConfigurarListaVariantes();
	void RefrescarListaVariantes();
	void RefrescarCategorias(const std::string& categoriaSeleccionada);
	bool SolicitarClaveMaestra(std::string& claveMaestra);
	bool ObtenerSkuSeleccionado(std::string& sku) const;
	bool AbrirEditorVariante(ProductVariant& variante, bool edicion);
	
	void OnAgregarVarianteClick(wxCommandEvent& event);
	void OnEditarVarianteClick(wxCommandEvent& event);
	void OnQuitarVarianteClick(wxCommandEvent& event);
	void OnGestionCategoriasClick(wxCommandEvent& event);
	void OnCloseDialog(wxCloseEvent& event);
	virtual void chkActivo(wxCommandEvent& event);
public:
	
	ProductDialogGUI(wxWindow* parent,
					 SistemaVentas* sistema,
					 const Producto* productoEditar,
					 const std::string& claveMaestraSesion = "");
	
protected:
	void OnSavepClick(wxCommandEvent& event) override;
	void OnCancelpClick(wxCommandEvent& event) override;
};

#endif
