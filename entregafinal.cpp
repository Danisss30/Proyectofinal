//Daniela Nohemy Divas Carrillo

#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <stdexcept>
#include <cmath>

using namespace std;

struct Producto
{
    int codigo;
    char nombre[50];
    float precio;
    int stock;
    bool activo;
    int vendidos;
};

struct DetalleVenta
{
    int codigoProducto;
    int cantidad;
    float precioUnitario;
    float subtotal;
};

struct Venta
{
    int numeroVenta;
    char fecha[20];

    int cantidadProductos;

    DetalleVenta detalles[20];

    float subtotal;
    float iva;
    float descuento;
    float total;
};

void registrarProducto();
void listarProductos();
void buscarPorCodigo();
void buscarPorNombre();
void actualizarStock();
void modificarPrecio();
void desactivarProducto();

void crearVenta();
int generarNumeroVenta();

void productosMenorStock();
void productosMasVendidos();
void ventasTotales();
void ventasPorMes();
void ordenarPrecioAsc();
void ordenarPrecioDesc();
void ordenarStock();
void ordenarVendidos();

void exportarReporteTXT();
void reiniciarInventario();
void estadisticasGenerales();


int main()
{
    int opcion;

    do
    {
        cout << endl;
        cout << "====================================" << endl;
        cout << " SISTEMA DE VENTAS E INVENTARIO " << endl;
        cout << "====================================" << endl;
        cout << endl;

        cout << "1. Registrar producto" << endl;
        cout << "2. Listar productos" << endl;
        cout << "3. Buscar por codigo" << endl;
        cout << "4. Buscar por nombre" << endl;
        cout << "5. Actualizar stock" << endl;
        cout << "6. Modificar precio" << endl;
        cout << "7. Desactivar producto" << endl;
        cout << "8. Crear venta" << endl;
        cout << "9. Reporte menor stock" << endl;
        cout << "10. Reporte mas vendidos" << endl;
        cout << "11. Ventas totales" << endl;
        cout << "12. Ventas por mes" << endl;
        cout << "13. Ordenar precio ascendente" << endl;
        cout << "14. Ordenar precio descendente" << endl;
        cout << "15. Ordenar por stock" << endl;
        cout << "16. Ordenar por vendidos" << endl;
        cout << "17. Exportar reporte TXT" << endl;
        cout << "18. Reiniciar inventario" << endl;
        cout << "19. Estadisticas generales" << endl;
        cout << "20. Salir" << endl;


        cout << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch(opcion)
        {
            case 1:
                registrarProducto();
                break;

            case 2:
                listarProductos();
                break;

            case 3:
                buscarPorCodigo();
                break;

            case 4:
                buscarPorNombre();
                break;

            case 5:
                actualizarStock();
                break;

            case 6:
                modificarPrecio();
                break;

            case 7:
                desactivarProducto();
                break;

            case 8:
                crearVenta();
                break;

            case 9:
                productosMenorStock();
                break;

            case 10:
                productosMasVendidos();
                break;

            case 11:
                ventasTotales();
                break;

            case 12:
                ventasPorMes();
                break;

             case 13:
                ordenarPrecioAsc();
                break;

            case 14:
                ordenarPrecioDesc();
                break;

            case 15:
                ordenarStock();
                break;

            case 16:
                ordenarVendidos();
                break;

            case 17:
                exportarReporteTXT();
                break;

            case 18:
                reiniciarInventario();
                break;

            case 19:
                estadisticasGenerales();
                break;

            case 20:
                cout << "Programa finalizado." << endl;

           
            default:
                cout << "Opcion invalida." << endl;
        }

    }
    while(opcion != 20);

    return 0;
}


void registrarProducto()
{
    Producto p;

    try
    {
        ofstream archivo(
        "productoss.dat",
        ios::binary | ios::app);

        if(!archivo)
        {
            throw runtime_error(
            "Error al abrir archivo");
        }

        cout << "Codigo: ";
        cin >> p.codigo;

        cin.ignore();

        cout << "Nombre: ";
        cin.getline(p.nombre,50);

        cout << "Precio: ";
        cin >> p.precio;

        cout << "Stock: ";
        cin >> p.stock;

        p.activo = true;
        p.vendidos = 0;

        archivo.write(
        (char*)&p,
        sizeof(Producto));

        archivo.close();

        cout << "Producto registrado." << endl;
    }
    catch(exception& e)
    {
        cout << e.what() << endl;
    }
}


void listarProductos()
{
    Producto p;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    if(!archivo)
    {
        cout << "No existe archivo." << endl;
        return;
    }

    cout << endl;
    cout << "LISTA DE PRODUCTOS" << endl;

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.activo)
        {
            cout << endl;
            cout << "Codigo: ";
            cout << p.codigo << endl;

            cout << "Nombre: ";
            cout << p.nombre << endl;

            cout << "Precio: Q";
            cout << p.precio << endl;

            cout << "Stock: ";
            cout << p.stock << endl;

            cout << "Vendidos: ";
            cout << p.vendidos << endl;
        }
    }

    archivo.close();
}


void buscarPorCodigo()
{
    Producto p;

    int codigo;

    bool encontrado = false;

    cout << "Codigo a buscar: ";
    cin >> codigo;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.codigo == codigo &&
           p.activo)
        {
            encontrado = true;

            cout << endl;
            cout << "Nombre: ";
            cout << p.nombre << endl;

            cout << "Precio: ";
            cout << p.precio << endl;

            cout << "Stock: ";
            cout << p.stock << endl;
        }
    }

    archivo.close();

    if(!encontrado)
    {
        cout << "Producto no encontrado." << endl;
    }
}


void buscarPorNombre()
{
    Producto p;

    char nombre[50];

    bool encontrado = false;

    cin.ignore();

    cout << "Nombre: ";
    cin.getline(nombre,50);

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(strcmp(p.nombre,nombre)==0
        && p.activo)
        {
            encontrado = true;

            cout << endl;
            cout << "Codigo: ";
            cout << p.codigo << endl;

            cout << "Precio: ";
            cout << p.precio << endl;

            cout << "Stock: ";
            cout << p.stock << endl;
        }
    }

    archivo.close();

    if(!encontrado)
    {
        cout << "Producto no encontrado." << endl;
    }
}


void actualizarStock()
{
    Producto p;

    int codigo;
    int nuevoStock;

    bool encontrado = false;

    fstream archivo(
    "productoss.dat",
    ios::binary | ios::in | ios::out);

    cout << "Codigo del producto: ";
    cin >> codigo;

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.codigo == codigo &&
           p.activo)
        {
            cout << "Nuevo stock: ";
            cin >> nuevoStock;

            p.stock = nuevoStock;

            archivo.seekp(
            -sizeof(Producto),
            ios::cur);

            archivo.write(
            (char*)&p,
            sizeof(Producto));

            encontrado = true;

            cout << "Stock actualizado." << endl;

            break;
        }
    }

    archivo.close();

    if(!encontrado)
    {
        cout << "Producto no encontrado." << endl;
    }
}


void modificarPrecio()
{
    Producto p;

    int codigo;

    float nuevoPrecio;

    bool encontrado = false;

    fstream archivo(
    "productoss.dat",
    ios::binary | ios::in | ios::out);

    cout << "Codigo del producto: ";
    cin >> codigo;

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.codigo == codigo &&
           p.activo)
        {
            cout << "Nuevo precio: ";
            cin >> nuevoPrecio;

            p.precio = nuevoPrecio;

            archivo.seekp(
            -sizeof(Producto),
            ios::cur);

            archivo.write(
            (char*)&p,
            sizeof(Producto));

            encontrado = true;

            cout << "Precio actualizado." << endl;

            break;
        }
    }

    archivo.close();

    if(!encontrado)
    {
        cout << "Producto no encontrado." << endl;
    }
}


void desactivarProducto()
{
    Producto p;

    int codigo;

    bool encontrado = false;

    fstream archivo(
    "productoss.dat",
    ios::binary | ios::in | ios::out);

    cout << "Codigo del producto: ";
    cin >> codigo;

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.codigo == codigo &&
           p.activo)
        {
            p.activo = false;

            archivo.seekp(
            -sizeof(Producto),
            ios::cur);

            archivo.write(
            (char*)&p,
            sizeof(Producto));

            encontrado = true;

            cout << "Producto desactivado." << endl;

            break;
        }
    }

    archivo.close();

    if(!encontrado)
    {
        cout << "Producto no encontrado." << endl;
    }
}


int generarNumeroVenta()
{
    Venta v;

    ifstream archivo(
    "ventas.dat",
    ios::binary);

    int contador = 0;

    while(
    archivo.read(
    (char*)&v,
    sizeof(Venta)))
    {
        contador++;
    }

    archivo.close();

    return contador + 1;
}

void productosMenorStock()
{
    Producto p;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    if(!archivo)
    {
        cout << "No existe archivo." << endl;
        return;
    }

    cout << endl;
    cout << "PRODUCTOS CON MENOR STOCK" << endl;

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.activo && p.stock <= 20)
        {
            cout << p.codigo << " ";
            cout << p.nombre << " ";
            cout << p.stock << endl;
        }
    }

    archivo.close();
}


void productosMasVendidos()
{
    Producto p;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    if(!archivo)
    {
        cout << "No existe archivo." << endl;
        return;
    }

    cout << endl;
    cout << "PRODUCTOS MAS VENDIDOS" << endl;

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.activo)
        {
            cout << p.nombre << " ";
            cout << p.vendidos << endl;
        }
    }

    archivo.close();
}


void ventasTotales()
{
    Venta v;

    float totalVentas = 0;

    ifstream archivo(
    "ventas.dat",
    ios::binary);

    if(!archivo)
    {
        cout << "No existen ventas." << endl;
        return;
    }

    while(
    archivo.read(
    (char*)&v,
    sizeof(Venta)))
    {
        totalVentas =
        totalVentas + v.total;
    }

    archivo.close();

    cout << endl;
    cout << "VENTAS ACUMULADAS" << endl;
    cout << "Total vendido: Q";
    cout << totalVentas << endl;
}


void ventasPorMes()
{
    float matriz[12][12] = {0};

    Venta v;

    ifstream archivo(
    "ventas.dat",
    ios::binary);

    while(
    archivo.read(
    (char*)&v,
    sizeof(Venta)))
    {
        int mes = 0;

        if(strlen(v.fecha) >= 5)
        {
            mes =
            (v.fecha[3]-'0') * 10 +
            (v.fecha[4]-'0');

            if(mes >= 1 && mes <= 12)
            {
                matriz[mes-1][0] =
                matriz[mes-1][0] +
                v.total;
            }
        }
    }

    archivo.close();

    cout << endl;
    cout << "VENTAS POR MES" << endl;

    for(int i=0;i<12;i++)
    {
        cout << "Mes ";
        cout << i+1;
        cout << ": Q";
        cout << matriz[i][0];
        cout << endl;
    }
}

void ordenarPrecioAsc()
{
    Producto productos[100];

    int n = 0;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    while(
    archivo.read(
    (char*)&productos[n],
    sizeof(Producto)))
    {
        n++;
    }

    archivo.close();

    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-i-1;j++)
        {
            if(productos[j].precio >
               productos[j+1].precio)
            {
                Producto aux;

                aux = productos[j];
                productos[j] = productos[j+1];
                productos[j+1] = aux;
            }
        }
    }

    cout << endl;
    cout << "PRECIO ASCENDENTE" << endl;

    for(int i=0;i<n;i++)
    {
        if(productos[i].activo)
        {
            cout << productos[i].nombre;
            cout << " Q";
            cout << productos[i].precio;
            cout << endl;
        }
    }
}


void ordenarPrecioDesc()
{
    Producto productos[100];

    int n = 0;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    while(
    archivo.read(
    (char*)&productos[n],
    sizeof(Producto)))
    {
        n++;
    }

    archivo.close();

    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-i-1;j++)
        {
            if(productos[j].precio <
               productos[j+1].precio)
            {
                Producto aux;

                aux = productos[j];
                productos[j] = productos[j+1];
                productos[j+1] = aux;
            }
        }
    }

    cout << endl;
    cout << "PRECIO DESCENDENTE" << endl;

    for(int i=0;i<n;i++)
    {
        if(productos[i].activo)
        {
            cout << productos[i].nombre;
            cout << " Q";
            cout << productos[i].precio;
            cout << endl;
        }
    }
}


void ordenarStock()
{
    Producto productos[100];

    int n = 0;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    while(
    archivo.read(
    (char*)&productos[n],
    sizeof(Producto)))
    {
        n++;
    }

    archivo.close();

    for(int i=0;i<n-1;i++)
    {
        int minimo = i;

        for(int j=i+1;j<n;j++)
        {
            if(productos[j].stock <
               productos[minimo].stock)
            {
                minimo = j;
            }
        }

        Producto aux;

        aux = productos[i];
        productos[i] = productos[minimo];
        productos[minimo] = aux;
    }

    cout << endl;
    cout << "ORDEN POR STOCK" << endl;

    for(int i=0;i<n;i++)
    {
        if(productos[i].activo)
        {
            cout << productos[i].nombre;
            cout << " ";
            cout << productos[i].stock;
            cout << endl;
        }
    }
}


void ordenarVendidos()
{
    Producto productos[100];

    int n = 0;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    while(
    archivo.read(
    (char*)&productos[n],
    sizeof(Producto)))
    {
        n++;
    }

    archivo.close();

    for(int i=0;i<n-1;i++)
    {
        int mayor = i;

        for(int j=i+1;j<n;j++)
        {
            if(productos[j].vendidos >
               productos[mayor].vendidos)
            {
                mayor = j;
            }
        }

        Producto aux;

        aux = productos[i];
        productos[i] = productos[mayor];
        productos[mayor] = aux;
    }

    cout << endl;
    cout << "PRODUCTOS MAS VENDIDOS" << endl;

    for(int i=0;i<n;i++)
    {
        if(productos[i].activo)
        {
            cout << productos[i].nombre;
            cout << " ";
            cout << productos[i].vendidos;
            cout << endl;
        }
    }
}
void exportarReporteTXT()
{
    Producto p;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    ofstream reporte(
    "reporte.txt");

    if(!archivo || !reporte)
    {
        cout << "Error al generar reporte." << endl;
        return;
    }

    reporte << "REPORTE DE PRODUCTOS" << endl;
    reporte << endl;

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.activo)
        {
            reporte << "Codigo: ";
            reporte << p.codigo;
            reporte << endl;

            reporte << "Nombre: ";
            reporte << p.nombre;
            reporte << endl;

            reporte << "Precio: Q";
            reporte << p.precio;
            reporte << endl;

            reporte << "Stock: ";
            reporte << p.stock;
            reporte << endl;

            reporte << "Vendidos: ";
            reporte << p.vendidos;
            reporte << endl;

            reporte << "---------------------";
            reporte << endl;
        }
    }

    archivo.close();
    reporte.close();

    cout << "Reporte exportado correctamente." << endl;
}
void reiniciarInventario()
{
    char respuesta;

    cout << "Desea reiniciar el inventario? (S/N): ";
    cin >> respuesta;

    if(respuesta == 'S' ||
       respuesta == 's')
    {
        ofstream archivo(
        "productoss.dat",
        ios::binary |
        ios::trunc);

        archivo.close();

        cout << "Inventario reiniciado." << endl;
    }
    else
    {
        cout << "Operacion cancelada." << endl;
    }
}
void estadisticasGenerales()
{
    Producto p;

    int totalProductos = 0;
    int stockTotal = 0;

    float valorInventario = 0;

    ifstream archivo(
    "productoss.dat",
    ios::binary);

    while(
    archivo.read(
    (char*)&p,
    sizeof(Producto)))
    {
        if(p.activo)
        {
            totalProductos++;

            stockTotal =
            stockTotal +
            p.stock;

            valorInventario =
            valorInventario +
            (p.stock * p.precio);
        }
    }

    archivo.close();

    cout << endl;
    cout << "ESTADISTICAS GENERALES" << endl;

    cout << "Productos activos: ";
    cout << totalProductos << endl;

    cout << "Stock total: ";
    cout << stockTotal << endl;

    cout << "Valor inventario: Q";
    cout << valorInventario << endl;
}




void crearVenta()
{
    Venta venta;

    cout << "Fecha (dd/mm/aaaa): ";
    cin >> venta.fecha;

    venta.subtotal = 0;
    venta.iva = 0;
    venta.descuento = 0;
    venta.total = 0;

    int totalArticulos = 0;

    cout << "Cantidad de productos: ";
    cin >> venta.cantidadProductos;

    for(int i = 0;
        i < venta.cantidadProductos;
        i++)
    {
        int codigo;
        int cantidad;

        cout << endl;

        cout << "Codigo producto: ";
        cin >> codigo;

        cout << "Cantidad: ";
        cin >> cantidad;

        Producto p;

        bool encontrado = false;


fstream archivo("productoss.dat", ios::binary | ios::in | ios::out);

if(!archivo.is_open())
{
    cout << "Error al abrir archivo de productos." << endl;
    return;
}

while(archivo.read((char*)&p, sizeof(Producto)))
{
    if(p.codigo == codigo && p.activo)
    {
        encontrado = true;

        if(cantidad > p.stock)
        {
            cout << "Stock insuficiente." << endl;
            archivo.close();
            break;
        }

        venta.detalles[i].codigoProducto = codigo;
        venta.detalles[i].cantidad = cantidad;
        venta.detalles[i].precioUnitario = p.precio;
        venta.detalles[i].subtotal = cantidad * p.precio;

        venta.subtotal += venta.detalles[i].subtotal;
        totalArticulos += cantidad;

        p.stock -= cantidad;
        p.vendidos += cantidad;

        archivo.seekp(-sizeof(Producto), ios::cur);
        archivo.write((char*)&p, sizeof(Producto));

        cout << "Producto agregado." << endl;

        break;
    }
}

        archivo.close();

        if(!encontrado)
        {
            cout << "Producto no encontrado." << endl;

        }
    }

    venta.iva =
    venta.subtotal * 0.12;

    if(venta.subtotal > 500)
    {
        venta.descuento =
        venta.descuento +
        (venta.subtotal * 0.05);
    }

    if(totalArticulos % 5 == 0)
    {
        venta.descuento =
        venta.descuento + 10;
    }

    venta.total =
    venta.subtotal +
    venta.iva -
    venta.descuento;

    venta.total =
    round(
        venta.total * 100)
    / 100;


    cout << fixed << setprecision(2);

    cout << endl;
    cout << "Subtotal: Q";
    cout << venta.subtotal << endl;

    cout << "IVA: Q";
    cout << venta.iva << endl;

    cout << "Descuento: Q";
    cout << venta.descuento << endl;

    cout << "Total: Q";
    cout << venta.total << endl;

    ofstream guardarVenta(
    "ventas.dat",
    ios::binary |
    ios::app);

    guardarVenta.write(
    (char*)&venta,
    sizeof(Venta));

    guardarVenta.close();

    cout << endl;
    cout << "Venta guardada correctamente." << endl;
}     