#include "SalesDialogGUI.h"

#include <wx/msgdlg.h>
#include <wx/textdlg.h>

#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>

static std::vector<std::string> Split(const std::string& s, char delim)
{
	std::vector<std::string> out;
	std::stringstream ss(s);
	std::string part;
	while (std::getline(ss, part, delim))
		out.push_back(part);
	return out;
}

static bool ContainsString(const std::vector<std::string>& v, const std::string& val)
{
	for (size_t i = 0; i < v.size(); ++i)
	{
		if (v[i] == val) return true;
	}
	return false;
}

static void SeleccionarProductoEnLista(wxListCtrl* list, const std::string& codigo)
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

SalesDialogGUI::SalesDialogGUI(wxWindow* parent, SistemaVentas* sistema)
	: SalesDialogBase(parent),
	m_sistema(sistema),
	m_filtro(""),
	m_codigoProductoSeleccionado("")
{
	m_spnCant->SetRange(1, 9999);
	m_spnCant->SetValue(1);

	ConfigurarListas();
	RefrescarProductos();
	RefrescarCarrito();
	RefrescarHistorialDesdeArchivo();
	
	m_btnFiltrar->Bind(wxEVT_BUTTON, [this](wxCommandEvent&){
		m_filtro = m_txtBuscar->GetValue().ToStdString();
		RefrescarProductos();
	});
	
	m_lstProductos->Bind(wxEVT_LIST_ITEM_SELECTED, [this](wxListEvent&){
		std::string codigo;
		if (ObtenerCodigoSeleccionadoProductos(codigo))
		{
			m_codigoProductoSeleccionado = codigo;
		}
		RefrescarSelectorVariantes();
	});
	
	m_choiceColor->Bind(wxEVT_CHOICE, [this](wxCommandEvent&){
		RefrescarTallesPorColor();
	});
	
	m_choiceTalle->Bind(wxEVT_CHOICE, [this](wxCommandEvent&){
		std::string codigo;
		std::string sku;
		if (ObtenerSeleccionVariante(codigo, sku))
		{
			const std::vector<Producto>& v = m_sistema->VerProductos();
			for (size_t i = 0; i < v.size(); ++i)
			{
				if (v[i].VerCodigo() == codigo)
				{
					int stock = v[i].VerStockPorSku(sku);
					m_lblStockVariante->SetLabel(wxString::Format("Stock variante: %d", stock));
					m_spnCant->SetRange(1, stock > 0 ? stock : 1);
					if (m_spnCant->GetValue() > (stock > 0 ? stock : 1))
					{
						m_spnCant->SetValue(stock > 0 ? stock : 1);
					}
					break;
				}
			}
		}
	});
	
	m_btnAgregar->Bind(wxEVT_BUTTON, [this](wxCommandEvent&){
		std::string codigo;
		std::string sku;
		if (!ObtenerSeleccionVariante(codigo, sku))
		{
			wxMessageBox("Selecciona producto, color y talle.", "Venta", wxOK | wxICON_WARNING, this);
			return;
		}
		
		int cant = m_spnCant->GetValue();
		bool ok = m_sistema->AgregarAlCarrito(codigo, sku, cant);
		
		if (!ok)
		{
			wxMessageBox("No se pudo agregar (stock insuficiente, variante inactiva o datos invalidos).",
						 "Carrito", wxOK | wxICON_ERROR, this);
			return;
		}
		
		RefrescarCarrito();
		RefrescarProductos();
		SeleccionarProductoEnLista(m_lstProductos, codigo);
		RefrescarSelectorVariantes();
	});
	
	m_btnCancelar->Bind(wxEVT_BUTTON, [this](wxCommandEvent&){
		int r = wxMessageBox("Cancelar la venta? (se vacia el carrito)", "Cancelar",
							 wxYES_NO | wxICON_QUESTION, this);
		if (r != wxYES) return;
		
		m_sistema->VaciarCarrito();
		RefrescarCarrito();
	});
	
	m_btnFinalizar->Bind(wxEVT_BUTTON, [this](wxCommandEvent&){
		wxTextEntryDialog dlgFecha(this, "Fecha (texto libre):", "Confirmar compra", "hoy", wxOK | wxCANCEL);
		if (dlgFecha.ShowModal() != wxID_OK) return;
		
		std::string fecha = dlgFecha.GetValue().ToStdString();
		if (fecha.size() == 0) fecha = "sin_fecha";
		
		bool ok = m_sistema->ConfirmarCompra(fecha);
		
		if (!ok)
		{
			wxMessageBox("No se pudo confirmar (carrito vacio o stock invalido).",
						 "Confirmar", wxOK | wxICON_ERROR, this);
			return;
		}
		
		wxMessageBox("Venta registrada.", "Confirmar",
					 wxOK | wxICON_INFORMATION, this);
		
		RefrescarProductos();
		RefrescarCarrito();
		RefrescarHistorialDesdeArchivo();
	});
	
	m_btnRefrescarHist->Bind(wxEVT_BUTTON, [this](wxCommandEvent&){
		RefrescarHistorialDesdeArchivo();
	});

	m_btnEliminarVenta->Bind(wxEVT_BUTTON, [this](wxCommandEvent&){
		long sel = m_lstHistorial->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
		if (sel == -1)
		{
			wxMessageBox("Selecciona una venta del historial.", "Eliminar venta", wxOK | wxICON_WARNING, this);
			return;
		}
		
		int numeroVenta = atoi(m_lstHistorial->GetItemText(sel, 0).ToStdString().c_str());
		if (numeroVenta <= 0)
		{
			wxMessageBox("No se pudo obtener el numero de venta.", "Eliminar venta", wxOK | wxICON_ERROR, this);
			return;
		}
		
		int r = wxMessageBox("Eliminar la venta seleccionada? Esta accion no se puede deshacer.",
							 "Eliminar venta", wxYES_NO | wxICON_QUESTION, this);
		if (r != wxYES) return;
		
		if (!m_sistema->EliminarVenta(numeroVenta))
		{
			wxMessageBox("No se pudo eliminar la venta.", "Eliminar venta", wxOK | wxICON_ERROR, this);
			return;
		}
		
		RefrescarHistorialDesdeArchivo();
	});
}

void SalesDialogGUI::ConfigurarListas()
{
	m_lstProductos->ClearAll();
	m_lstProductos->InsertColumn(0, "Codigo");
	m_lstProductos->InsertColumn(1, "Nombre");
	m_lstProductos->InsertColumn(2, "Precio base");
	m_lstProductos->InsertColumn(3, "Stock total");
	m_lstProductos->SetColumnWidth(0, 100);
	m_lstProductos->SetColumnWidth(1, 260);
	m_lstProductos->SetColumnWidth(2, 100);
	m_lstProductos->SetColumnWidth(3, 90);
	
	m_lstCarrito->ClearAll();
	m_lstCarrito->InsertColumn(0, "SKU");
	m_lstCarrito->InsertColumn(1, "Cant");
	m_lstCarrito->InsertColumn(2, "Precio");
	m_lstCarrito->InsertColumn(3, "Ganancia");
	m_lstCarrito->SetColumnWidth(0, 180);
	m_lstCarrito->SetColumnWidth(1, 60);
	m_lstCarrito->SetColumnWidth(2, 90);
	m_lstCarrito->SetColumnWidth(3, 100);
	
	m_lstHistorial->ClearAll();
	m_lstHistorial->InsertColumn(0, "Nro");
	m_lstHistorial->InsertColumn(1, "Email");
	m_lstHistorial->InsertColumn(2, "Fecha");
	m_lstHistorial->InsertColumn(3, "Ganancia");
	m_lstHistorial->SetColumnWidth(0, 60);
	m_lstHistorial->SetColumnWidth(1, 200);
	m_lstHistorial->SetColumnWidth(2, 120);
	m_lstHistorial->SetColumnWidth(3, 90);
}

bool SalesDialogGUI::ObtenerCodigoSeleccionadoProductos(std::string& codigo) const
{
	long sel = m_lstProductos->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
	if (sel == -1) return false;
	codigo = m_lstProductos->GetItemText(sel, 0).ToStdString();
	return true;
}

bool SalesDialogGUI::ObtenerSeleccionVariante(std::string& codigoProducto, std::string& skuVariante) const
{
	if (!ObtenerCodigoSeleccionadoProductos(codigoProducto))
	{
		return false;
	}
	if (m_choiceColor->GetSelection() == wxNOT_FOUND || m_choiceTalle->GetSelection() == wxNOT_FOUND)
	{
		return false;
	}
	
	std::string color = m_choiceColor->GetStringSelection().ToStdString();
	std::string talle = m_choiceTalle->GetStringSelection().ToStdString();
	
	const std::vector<Producto>& productos = m_sistema->VerProductos();
	for (size_t i = 0; i < productos.size(); ++i)
	{
		if (productos[i].VerCodigo() != codigoProducto) continue;
		
		const std::vector<ProductVariant>& vars = productos[i].VerVariantes();
		for (size_t j = 0; j < vars.size(); ++j)
		{
			if (!vars[j].EstaActiva()) continue;
			if (vars[j].VerColor() == color && vars[j].VerTalle() == talle)
			{
				skuVariante = vars[j].VerSku();
				return true;
			}
		}
	}
	
	return false;
}

void SalesDialogGUI::RefrescarProductos()
{
	std::string codigoPrevio;
	ObtenerCodigoSeleccionadoProductos(codigoPrevio);
	if (codigoPrevio.size() == 0)
	{
		codigoPrevio = m_codigoProductoSeleccionado;
	}
	
	m_lstProductos->DeleteAllItems();
	
	const std::vector<Producto>& v = m_sistema->VerProductos();
	long row = 0;
	for (size_t i = 0; i < v.size(); ++i)
	{
		const Producto& p = v[i];
		if (!p.EstaActivo()) continue;
		
		if (m_filtro.size() != 0)
		{
			if (p.VerCodigo().find(m_filtro) == std::string::npos &&
				p.VerNombre().find(m_filtro) == std::string::npos &&
				p.VerCategoria().find(m_filtro) == std::string::npos &&
				p.VerTipo().find(m_filtro) == std::string::npos)
			{
				continue;
			}
		}
		
		long r = m_lstProductos->InsertItem(row, p.VerCodigo());
		m_lstProductos->SetItem(r, 1, p.VerNombre());
		m_lstProductos->SetItem(r, 2, wxString::Format("%.2f", p.VerPrecioVenta()));
		m_lstProductos->SetItem(r, 3, wxString::Format("%d", p.VerStock()));
		row++;
	}
	
	if (codigoPrevio.size() > 0)
	{
		SeleccionarProductoEnLista(m_lstProductos, codigoPrevio);
	}
	
	if (m_lstProductos->GetSelectedItemCount() == 0 && m_lstProductos->GetItemCount() > 0)
	{
		m_lstProductos->SetItemState(0, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
		m_lstProductos->EnsureVisible(0);
	}
	
	std::string codigoSel;
	if (ObtenerCodigoSeleccionadoProductos(codigoSel))
	{
		m_codigoProductoSeleccionado = codigoSel;
	}
	
	RefrescarSelectorVariantes();
}

void SalesDialogGUI::RefrescarSelectorVariantes()
{
	m_choiceColor->Clear();
	m_choiceTalle->Clear();
	m_lblStockVariante->SetLabel("Stock variante: -");
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionadoProductos(codigo))
	{
		return;
	}
	
	m_codigoProductoSeleccionado = codigo;
	
	const std::vector<Producto>& productos = m_sistema->VerProductos();
	for (size_t i = 0; i < productos.size(); ++i)
	{
		if (productos[i].VerCodigo() != codigo) continue;
		
		const std::vector<ProductVariant>& vars = productos[i].VerVariantes();
		std::vector<std::string> colores;
		for (size_t j = 0; j < vars.size(); ++j)
		{
			if (!vars[j].EstaActiva()) continue;
			if (!ContainsString(colores, vars[j].VerColor()))
			{
				colores.push_back(vars[j].VerColor());
			}
		}
		
		for (size_t j = 0; j < colores.size(); ++j)
		{
			m_choiceColor->Append(colores[j]);
		}
		
		if (m_choiceColor->GetCount() > 0)
		{
			m_choiceColor->SetSelection(0);
			RefrescarTallesPorColor();
		}
		break;
	}
}

void SalesDialogGUI::RefrescarTallesPorColor()
{
	m_choiceTalle->Clear();
	m_lblStockVariante->SetLabel("Stock variante: -");
	
	if (m_choiceColor->GetSelection() == wxNOT_FOUND)
	{
		return;
	}
	
	std::string codigo;
	if (!ObtenerCodigoSeleccionadoProductos(codigo))
	{
		return;
	}
	
	std::string color = m_choiceColor->GetStringSelection().ToStdString();
	const std::vector<Producto>& productos = m_sistema->VerProductos();
	
	for (size_t i = 0; i < productos.size(); ++i)
	{
		if (productos[i].VerCodigo() != codigo) continue;
		
		const std::vector<ProductVariant>& vars = productos[i].VerVariantes();
		for (size_t j = 0; j < vars.size(); ++j)
		{
			if (!vars[j].EstaActiva()) continue;
			if (vars[j].VerColor() == color)
			{
				m_choiceTalle->Append(vars[j].VerTalle());
			}
		}
		
		if (m_choiceTalle->GetCount() > 0)
		{
			m_choiceTalle->SetSelection(0);
			std::string sku;
			std::string codigoProducto;
			if (ObtenerSeleccionVariante(codigoProducto, sku))
			{
				int stock = productos[i].VerStockPorSku(sku);
				m_lblStockVariante->SetLabel(wxString::Format("Stock variante: %d", stock));
				m_spnCant->SetRange(1, stock > 0 ? stock : 1);
				if (m_spnCant->GetValue() > (stock > 0 ? stock : 1))
				{
					m_spnCant->SetValue(stock > 0 ? stock : 1);
				}
			}
		}
		break;
	}
}

void SalesDialogGUI::RefrescarCarrito()
{
	m_lstCarrito->DeleteAllItems();
	
	const std::vector<LineaVenta>& items = m_sistema->VerCarritoItems();
	for (size_t i = 0; i < items.size(); ++i)
	{
		const LineaVenta& lv = items[i];
		long r = m_lstCarrito->InsertItem((long)i, lv.VerCodigoProducto());
		m_lstCarrito->SetItem(r, 1, wxString::Format("%d", lv.VerCantidad()));
		m_lstCarrito->SetItem(r, 2, wxString::Format("%.2f", lv.VerPrecioUnitario()));
		
		float gananciaLinea = m_sistema->CalcularGananciaLinea(lv.VerCodigoProducto(),
								 lv.VerCantidad(),
								 lv.VerPrecioUnitario());
		m_lstCarrito->SetItem(r, 3, wxString::Format("%.2f", gananciaLinea));
	}
	
	m_lblTotal->SetLabel(wxString::Format("%.2f", m_sistema->VerTotalCarrito()));
}

void SalesDialogGUI::RefrescarHistorialDesdeArchivo()
{
	m_lstHistorial->DeleteAllItems();
	
	std::ifstream f("ventas.txt");
	if (!f.is_open()) return;
	
	std::string linea;
	long row = 0;
	
	while (std::getline(f, linea))
	{
		if (linea.size() == 0) continue;
		
		std::vector<std::string> parts = Split(linea, ';');
		if (parts.size() < 4) continue;
		
		std::string nro = parts[0];
		std::string email = parts[1];
		std::string fecha = parts[2];
		std::string itemsStr = parts[3];
		
		float total = 0.0f;
		std::vector<std::string> items = Split(itemsStr, '|');
		for (size_t i = 0; i < items.size(); ++i)
		{
			std::vector<std::string> c = Split(items[i], ',');
			if (c.size() < 3) continue;
			std::string codigo = c[0];
			int cant = atoi(c[1].c_str());
			float precioVenta = (float)atof(c[2].c_str());
			if (c.size() >= 4)
			{
				float precioCompra = (float)atof(c[3].c_str());
				total += cant * (precioVenta - precioCompra);
			}
			else
			{
				total += m_sistema->CalcularGananciaLinea(codigo, cant, precioVenta);
			}
		}
		long r = m_lstHistorial->InsertItem(row, nro);
		m_lstHistorial->SetItem(r, 1, email);
		m_lstHistorial->SetItem(r, 2, fecha);
		m_lstHistorial->SetItem(r, 3, wxString::Format("%.2f", total));
		row++;
	}
	
	f.close();
}
