#include "ProductsDialogGUI.h"
#include "ProductDialogGUI.h"

#include <wx/msgdlg.h>
#include <wx/textdlg.h>
#include <wx/checkbox.h>

#include <sstream>

static bool EsDigitoSimple(char c)
{
	return c >= '0' && c <= '9';
}

static bool EsLetraMayusculaSimple(char c)
{
	return c >= 'A' && c <= 'Z';
}

static bool EsLetraMinusculaSimple(char c)
{
	return c >= 'a' && c <= 'z';
}

static bool EsAlfaNumSimple(char c)
{
	return EsDigitoSimple(c) || EsLetraMayusculaSimple(c) || EsLetraMinusculaSimple(c);
}

static char AMayusculaSimple(char c)
{
	if (EsLetraMinusculaSimple(c))
	{
		return c - ('a' - 'A');
	}
	return c;
}

static std::string SanitizarSkuToken(const std::string& valor, const std::string& fallback)
{
	std::string out = "";
	for (size_t i = 0; i < valor.size(); ++i)
	{
		char c = valor[i];
		if (EsAlfaNumSimple(c))
		{
			out += AMayusculaSimple(c);
		}
	}
	if (out.size() == 0)
	{
		return fallback;
	}
	return out;
}

static std::string ConstruirSku(const std::string& codigo, const std::string& color, const std::string& talle)
{
	std::string cod = SanitizarSkuToken(codigo, "PRD");
	std::string col = SanitizarSkuToken(color, "NA");
	std::string tal = SanitizarSkuToken(talle, "UNI");
	return cod + "-" + col + "-" + tal;
}

class VariantEditorDialogMini : public wxDialog
{
private:
	wxTextCtrl* m_txtColor;
	wxTextCtrl* m_txtTalle;
	wxTextCtrl* m_txtStock;
	wxTextCtrl* m_txtLargo;
	wxTextCtrl* m_txtAncho;
	wxTextCtrl* m_txtPrecioOverride;
	wxCheckBox* m_chkActiva;
	std::string m_codigoProducto;
	
	bool ParseFloat(const wxString& s, float& out) const
	{
		std::stringstream ss;
		ss << s.ToStdString();
		ss >> out;
		return !ss.fail() && ss.eof();
	}
	
	bool ParseInt(const wxString& s, int& out) const
	{
		std::stringstream ss;
		ss << s.ToStdString();
		ss >> out;
		return !ss.fail() && ss.eof();
	}
	
public:
	VariantEditorDialogMini(wxWindow* parent, const std::string& codigoProducto, const ProductVariant* original)
		: wxDialog(parent,
				   wxID_ANY,
				   original ? "Editar variante" : "Agregar variante",
				   wxDefaultPosition,
				   wxDefaultSize,
				   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
		m_txtColor(NULL),
		m_txtTalle(NULL),
		m_txtStock(NULL),
		m_txtLargo(NULL),
		m_txtAncho(NULL),
		m_txtPrecioOverride(NULL),
		m_chkActiva(NULL),
		m_codigoProducto(codigoProducto)
	{
		wxBoxSizer* sMain = new wxBoxSizer(wxVERTICAL);
		wxFlexGridSizer* fg = new wxFlexGridSizer(0, 2, 6, 6);
		fg->AddGrowableCol(1, 1);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Color"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtColor = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtColor, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Talle"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtTalle = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtTalle, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Stock"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtStock = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtStock, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Largo"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtLargo = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtLargo, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Ancho"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtAncho = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtAncho, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Precio override (opcional)"), 0, wxALIGN_CENTER_VERTICAL);
		m_txtPrecioOverride = new wxTextCtrl(this, wxID_ANY);
		fg->Add(m_txtPrecioOverride, 1, wxEXPAND);
		
		fg->Add(new wxStaticText(this, wxID_ANY, "Activa"), 0, wxALIGN_CENTER_VERTICAL);
		m_chkActiva = new wxCheckBox(this, wxID_ANY, "");
		m_chkActiva->SetValue(true);
		fg->Add(m_chkActiva, 1, wxEXPAND);
		
		sMain->Add(fg, 1, wxALL | wxEXPAND, 8);
		sMain->Add(CreateSeparatedButtonSizer(wxOK | wxCANCEL), 0, wxALL | wxEXPAND, 8);
		SetSizerAndFit(sMain);
		
		if (original != NULL)
		{
			m_txtColor->SetValue(original->VerColor());
			m_txtTalle->SetValue(original->VerTalle());
			m_txtStock->SetValue(wxString::Format("%d", original->VerStock()));
			m_txtLargo->SetValue(wxString::Format("%.2f", original->VerLargo()));
			m_txtAncho->SetValue(wxString::Format("%.2f", original->VerAncho()));
			if (original->TienePrecioVentaOverride())
			{
				m_txtPrecioOverride->SetValue(wxString::Format("%.2f", original->VerPrecioVentaOverride()));
			}
			m_chkActiva->SetValue(original->EstaActiva());
		}
	}
	
	bool ConstruirVariante(ProductVariant& out, wxString& error) const
	{
		std::string color = m_txtColor->GetValue().ToStdString();
		std::string talle = m_txtTalle->GetValue().ToStdString();
		int stock = 0;
		float largo = 0.0f;
		float ancho = 0.0f;
		
		if (color.size() == 0 || talle.size() == 0)
		{
			error = "Color y talle son obligatorios.";
			return false;
		}
		if (!ParseInt(m_txtStock->GetValue(), stock) || stock < 0)
		{
			error = "Stock invalido (>= 0).";
			return false;
		}
		if (!ParseFloat(m_txtLargo->GetValue(), largo) || largo < 0.0f)
		{
			error = "Largo invalido (>= 0).";
			return false;
		}
		if (!ParseFloat(m_txtAncho->GetValue(), ancho) || ancho < 0.0f)
		{
			error = "Ancho invalido (>= 0).";
			return false;
		}
		
		std::string skuGenerado = ConstruirSku(m_codigoProducto, color, talle);
		out = ProductVariant(skuGenerado, color, talle, stock, largo, ancho);
		
		std::string precioOverrideTxt = m_txtPrecioOverride->GetValue().ToStdString();
		if (precioOverrideTxt.size() > 0)
		{
			float precioOverride = 0.0f;
			if (!ParseFloat(m_txtPrecioOverride->GetValue(), precioOverride) || precioOverride < 0.0f)
			{
				error = "Precio override invalido (>= 0) o vacio.";
				return false;
			}
			out.CambiarPrecioVentaOverride(precioOverride);
		}
		
		out.CambiarActiva(m_chkActiva->GetValue());
		return true;
	}
};

static void SeleccionarProductoPorCodigo(wxListCtrl* list, const std::string& codigo)
{
	if (list == NULL) return;
	for (long i = 0; i < list->GetItemCount(); ++i)
	{
		if (list->GetItemText(i, 0).ToStdString() == codigo)
		{
			list->SetItemState(i, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
			list->EnsureVisible(i);
			break;
		}
	}
}

ProductsDialogGUI::ProductsDialogGUI(wxWindow* parent, SistemaVentas* sistema)
	: ProductsDialog(parent),
	m_sistema(sistema),
	m_filtro("")
{
	lblDetalle->SetLabel("Detalle + Variantes del producto seleccionado");
	lblStock->SetLabel("Stock total");
	
	
	lblDetalle->SetMinSize(wxSize(-1, 110));
	
	ConfigurarLista();
	ConfigurarListaVariantes();
	
	Refrescar();
}

void ProductsDialogGUI::ConfigurarLista()
{
	listProd->ClearAll();
	listProd->InsertColumn(0, "Codigo");
	listProd->InsertColumn(1, "Nombre");
	listProd->InsertColumn(2, "Categoria");
	listProd->InsertColumn(3, "Activo");
	listProd->SetColumnWidth(0, 90);
	listProd->SetColumnWidth(1, 320);
	listProd->SetColumnWidth(2, 170);
	listProd->SetColumnWidth(3, 80);
}

void ProductsDialogGUI::ConfigurarListaVariantes()
{
	listVarProd->ClearAll();
	listVarProd->InsertColumn(0, "Color");
	listVarProd->InsertColumn(1, "Talle");
	listVarProd->InsertColumn(2, "Stock");
	listVarProd->InsertColumn(3, "Largo");
	listVarProd->InsertColumn(4, "Ancho");
	listVarProd->InsertColumn(5, "PrecioVar");
	listVarProd->InsertColumn(6, "SKU");
	
	listVarProd->SetColumnWidth(0, 90);
	listVarProd->SetColumnWidth(1, 70);
	listVarProd->SetColumnWidth(2, 60);
	listVarProd->SetColumnWidth(3, 70);
	listVarProd->SetColumnWidth(4, 70);
	listVarProd->SetColumnWidth(5, 80);
	listVarProd->SetColumnWidth(6, 0);
}

int ProductsDialogGUI::BuscarIndexPorCodigo(const std::vector<Producto>& v, const std::string& codigo) const
{
	for (size_t i = 0; i < v.size(); ++i)
	{
		if (v[i].VerCodigo() == codigo) return (int)i;
	}
	return -1;
}

bool ProductsDialogGUI::ObtenerSkuVarianteSeleccionada(std::string& sku) const
{
	long sel = listVarProd->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
	if (sel == -1) return false;
	sku = listVarProd->GetItemText(sel, 6).ToStdString();
	return sku.size() > 0;
}

bool ProductsDialogGUI::SolicitarClaveMaestra(std::string& claveMaestra)
{
	claveMaestra = "";
	if (m_sistema->UsuarioActualEsAdmin())
	{
		return true;
	}
	
	wxTextEntryDialog dlgClave(this,
							   "No sos admin. Ingresa clave maestra:",
							   "Permiso requerido",
							   "",
							   wxOK | wxCANCEL | wxTE_PASSWORD);
	if (dlgClave.ShowModal() != wxID_OK)
	{
		return false;
	}
	
	claveMaestra = dlgClave.GetValue().ToStdString();
	if (!m_sistema->EsClaveMaestraValida(claveMaestra))
	{
		wxMessageBox("Clave maestra incorrecta.", "Permisos", wxOK | wxICON_ERROR, this);
		return false;
	}
	return true;
}

void ProductsDialogGUI::CargarLista(const std::vector<Producto>& productos)
{
	listProd->DeleteAllItems();
	for (size_t i = 0; i < productos.size(); ++i)
	{
		const Producto& p = productos[i];
		long row = listProd->InsertItem((long)i, p.VerCodigo());
		listProd->SetItem(row, 1, p.VerNombre());
		listProd->SetItem(row, 2, p.VerCategoria());
		listProd->SetItem(row, 3, p.EstaActivo() ? "Si" : "No");
	}
}

void ProductsDialogGUI::CargarListaVariantes(const Producto& producto)
{
	listVarProd->DeleteAllItems();
	const std::vector<ProductVariant>& vars = producto.VerVariantes();
	for (size_t i = 0; i < vars.size(); ++i)
	{
		const ProductVariant& v = vars[i];
		wxString color = v.VerColor();
		if (!v.EstaActiva())
		{
			color += " (inactiva)";
		}
		
		long row = listVarProd->InsertItem((long)i, color);
		listVarProd->SetItem(row, 1, v.VerTalle());
		listVarProd->SetItem(row, 2, wxString::Format("%d", v.VerStock()));
		listVarProd->SetItem(row, 3, wxString::Format("%.2f", v.VerLargo()));
		listVarProd->SetItem(row, 4, wxString::Format("%.2f", v.VerAncho()));
		if (v.TienePrecioVentaOverride())
		{
			listVarProd->SetItem(row, 5, wxString::Format("%.2f", v.VerPrecioVentaOverride()));
		}
		else
		{
			listVarProd->SetItem(row, 5, "-");
		}
		listVarProd->SetItem(row, 6, v.VerSku());
	}
}

void ProductsDialogGUI::Refrescar()
{
	const std::vector<Producto>& todos = m_sistema->VerProductos();
	std::string codigoSeleccionado;
	ObtenerCodigoSeleccionado(codigoSeleccionado);
	
	if (m_filtro.size() == 0)
	{
		CargarLista(todos);
	}
	else
	{
		std::vector<Producto> filtrados;
		for (size_t i = 0; i < todos.size(); ++i)
		{
			const Producto& p = todos[i];
			if (p.VerCodigo().find(m_filtro) != std::string::npos ||
				p.VerNombre().find(m_filtro) != std::string::npos ||
				p.VerCategoria().find(m_filtro) != std::string::npos)
			{
				filtrados.push_back(p);
			}
		}
		CargarLista(filtrados);
	}
	
	if (codigoSeleccionado.size() > 0)
	{
		SeleccionarProductoPorCodigo(listProd, codigoSeleccionado);
	}
	
	ActualizarPanelLateral();
}

bool ProductsDialogGUI::ObtenerCodigoSeleccionado(std::string& codigo) const
{
	long sel = listProd->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
	if (sel == -1) return false;
	codigo = listProd->GetItemText(sel, 0).ToStdString();
	return true;
}

void ProductsDialogGUI::ActualizarPanelLateral()
{
	std::string codigo;
	if (!ObtenerCodigoSeleccionado(codigo))
	{
		lblDetalle->SetLabel("Detalle");
		lblStock->SetLabel("Stock");
		listVarProd->DeleteAllItems();
		return;
	}
	
	const std::vector<Producto>& v = m_sistema->VerProductos();
	int idx = BuscarIndexPorCodigo(v, codigo);
	if (idx == -1)
	{
		lblDetalle->SetLabel("Detalle");
		lblStock->SetLabel("Stock");
		listVarProd->DeleteAllItems();
		return;
	}
	
	const Producto& p = v[(size_t)idx];
	wxString detalle;
	detalle << "Codigo: " << p.VerCodigo() << "\n";
	detalle << "Nombre: " << p.VerNombre() << "\n";
	detalle << "Categoria: " << p.VerCategoria() << "\n";
	detalle << "Tipo: " << p.VerTipo() << "\n";
	detalle << wxString::Format("Precio base: %.2f", p.VerPrecioVenta());
	lblDetalle->SetLabel(detalle);
	
	lblStock->SetLabel(wxString::Format("Stock total: %d", p.VerStock()));
	CargarListaVariantes(p);
	
	
	lblDetalle->Wrap(340);
	lblDetalle->InvalidateBestSize();
	pnlSlide->Layout();
	Layout();
	Refresh();
}

void ProductsDialogGUI::OnListSelected(wxListEvent& event)
{
	ActualizarPanelLateral();
}

void ProductsDialogGUI::OnFilterClick(wxCommandEvent& event)
{
	m_filtro = txtBusca->GetValue().ToStdString();
	Refrescar();
}

void ProductsDialogGUI::OnAgregarClick(wxCommandEvent& event)
{
	std::string claveMaestra;
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	ProductDialogGUI dlg(this, m_sistema, NULL, claveMaestra);
	int rc = dlg.ShowModal();
	if (rc == wxID_OK || rc == wxID_APPLY)
	{
		Refrescar();
	}
}

void ProductsDialogGUI::OnEditarClick(wxCommandEvent& event)
{
	std::string claveMaestra;
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionado(codigo))
	{
		wxMessageBox("Selecciona un producto.", "Editar",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	const std::vector<Producto>& v = m_sistema->VerProductos();
	int idx = BuscarIndexPorCodigo(v, codigo);
	if (idx == -1)
	{
		wxMessageBox("No se encontro el producto.", "Editar",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	Producto p = v[(size_t)idx];
	ProductDialogGUI dlg(this, m_sistema, &p, claveMaestra);
	int rc = dlg.ShowModal();
	if (rc == wxID_OK || rc == wxID_APPLY)
	{
		Refrescar();
		SeleccionarProductoPorCodigo(listProd, codigo);
	}
}

void ProductsDialogGUI::OnEliminarClick(wxCommandEvent& event)
{
	std::string claveMaestra;
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionado(codigo))
	{
		wxMessageBox("Selecciona un producto.", "Eliminar",
					 wxOK | wxICON_WARNING, this);
		return;
	}
	
	int r = wxMessageBox("Seguro que queres eliminar este producto?\n"
						 "Esta accion NO se puede deshacer.",
						 "Eliminar", wxYES_NO | wxICON_QUESTION, this);
	if (r != wxYES) return;
	
	bool ok = m_sistema->EliminarProducto(codigo, claveMaestra);
	if (!ok)
	{
		wxMessageBox("No se pudo eliminar el producto.\n"
					 "Puede ser que no exista o este en el carrito actual.",
					 "Eliminar", wxOK | wxICON_ERROR, this);
		return;
	}
	
	Refrescar();
}

void ProductsDialogGUI::OnAgregarVarianteClick(wxCommandEvent& event)
{
	std::string claveMaestra;
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionado(codigo))
	{
		wxMessageBox("Selecciona un producto.", "Variantes", wxOK | wxICON_WARNING, this);
		return;
	}
	
	ProductVariant nueva("", "", "", 0, 0.0f, 0.0f);
	while (true)
	{
		VariantEditorDialogMini dlg(this, codigo, NULL);
		if (dlg.ShowModal() != wxID_OK) return;
		
		wxString error;
		if (dlg.ConstruirVariante(nueva, error)) break;
		wxMessageBox(error, "Validacion", wxOK | wxICON_WARNING, this);
	}
	
	bool ok = m_sistema->AgregarVarianteProducto(codigo, nueva, claveMaestra);
	if (!ok)
	{
		wxMessageBox("No se pudo agregar la variante (SKU o combinacion repetida).",
					 "Variantes", wxOK | wxICON_ERROR, this);
		return;
	}
	
	Refrescar();
	SeleccionarProductoPorCodigo(listProd, codigo);
}

void ProductsDialogGUI::OnEditarVarianteClick(wxCommandEvent& event)
{
	std::string claveMaestra;
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionado(codigo))
	{
		wxMessageBox("Selecciona un producto.", "Variantes", wxOK | wxICON_WARNING, this);
		return;
	}
	
	std::string sku;
	if (!ObtenerSkuVarianteSeleccionada(sku))
	{
		wxMessageBox("Selecciona una variante.", "Variantes", wxOK | wxICON_WARNING, this);
		return;
	}
	
	const std::vector<Producto>& v = m_sistema->VerProductos();
	int idx = BuscarIndexPorCodigo(v, codigo);
	if (idx == -1) return;
	
	ProductVariant base("", "", "", 0, 0.0f, 0.0f);
	if (!v[(size_t)idx].BuscarVariante(sku, base))
	{
		wxMessageBox("No se encontro la variante seleccionada.", "Variantes",
					 wxOK | wxICON_ERROR, this);
		return;
	}
	
	ProductVariant editada("", "", "", 0, 0.0f, 0.0f);
	while (true)
	{
		VariantEditorDialogMini dlg(this, codigo, &base);
		if (dlg.ShowModal() != wxID_OK) return;
		wxString error;
		if (dlg.ConstruirVariante(editada, error)) break;
		wxMessageBox(error, "Validacion", wxOK | wxICON_WARNING, this);
	}
	
	bool ok = m_sistema->ModificarVarianteProducto(codigo, sku, editada, claveMaestra);
	if (!ok)
	{
		wxMessageBox("No se pudo editar la variante.", "Variantes", wxOK | wxICON_ERROR, this);
		return;
	}
	
	Refrescar();
	SeleccionarProductoPorCodigo(listProd, codigo);
}

void ProductsDialogGUI::OnQuitarVarianteClick(wxCommandEvent& event)
{
	std::string claveMaestra;
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionado(codigo))
	{
		wxMessageBox("Selecciona un producto.", "Variantes", wxOK | wxICON_WARNING, this);
		return;
	}
	
	std::string sku;
	if (!ObtenerSkuVarianteSeleccionada(sku))
	{
		wxMessageBox("Selecciona una variante.", "Variantes", wxOK | wxICON_WARNING, this);
		return;
	}
	
	int r = wxMessageBox("Quitar variante seleccionada?", "Variantes",
						 wxYES_NO | wxICON_QUESTION, this);
	if (r != wxYES) return;
	
	bool ok = m_sistema->EliminarVarianteProducto(codigo, sku, claveMaestra);
	if (!ok)
	{
		wxMessageBox("No se pudo quitar la variante. Debe quedar al menos 1 variante por producto.",
					 "Variantes", wxOK | wxICON_ERROR, this);
		return;
	}
	
	Refrescar();
	SeleccionarProductoPorCodigo(listProd, codigo);
}

void ProductsDialogGUI::OnSumaClick(wxCommandEvent& event)
{
	std::string claveMaestra;
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionado(codigo))
	{
		wxMessageBox("Selecciona un producto.", "Sumar stock", wxOK | wxICON_WARNING, this);
		return;
	}
	
	std::string sku;
	if (!ObtenerSkuVarianteSeleccionada(sku))
	{
		wxMessageBox("Selecciona una variante.", "Sumar stock", wxOK | wxICON_WARNING, this);
		return;
	}
	
	wxTextEntryDialog dlgCant(this, "Cantidad a sumar:", "Sumar stock", "1", wxOK | wxCANCEL);
	if (dlgCant.ShowModal() != wxID_OK) return;
	
	int cant = atoi(dlgCant.GetValue().ToStdString().c_str());
	if (cant <= 0)
	{
		wxMessageBox("La cantidad debe ser > 0.", "Error", wxOK | wxICON_ERROR, this);
		return;
	}
	
	bool ok = m_sistema->AjustarStockVarianteProducto(codigo, sku, cant, claveMaestra);
	if (!ok)
	{
		wxMessageBox("No se pudo sumar stock.", "Error", wxOK | wxICON_ERROR, this);
		return;
	}
	
	Refrescar();
	SeleccionarProductoPorCodigo(listProd, codigo);
}

void ProductsDialogGUI::OnRestaStockClick(wxCommandEvent& event)
{
	std::string claveMaestra;
	if (!SolicitarClaveMaestra(claveMaestra))
	{
		return;
	}
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionado(codigo))
	{
		wxMessageBox("Selecciona un producto.", "Restar stock", wxOK | wxICON_WARNING, this);
		return;
	}
	
	std::string sku;
	if (!ObtenerSkuVarianteSeleccionada(sku))
	{
		wxMessageBox("Selecciona una variante.", "Restar stock", wxOK | wxICON_WARNING, this);
		return;
	}
	
	wxTextEntryDialog dlgCant(this, "Cantidad a restar:", "Restar stock", "1", wxOK | wxCANCEL);
	if (dlgCant.ShowModal() != wxID_OK) return;
	
	int cant = atoi(dlgCant.GetValue().ToStdString().c_str());
	if (cant <= 0)
	{
		wxMessageBox("La cantidad debe ser > 0.", "Error", wxOK | wxICON_ERROR, this);
		return;
	}
	
	bool ok = m_sistema->AjustarStockVarianteProducto(codigo, sku, -cant, claveMaestra);
	if (!ok)
	{
		wxMessageBox("No se pudo restar stock.", "Error", wxOK | wxICON_ERROR, this);
		return;
	}
	
	Refrescar();
	SeleccionarProductoPorCodigo(listProd, codigo);
}
