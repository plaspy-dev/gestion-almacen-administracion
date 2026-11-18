# Gestión de almacén y administración
[English](#english) · [Español](#español)

## English


Legacy Windows app for warehouse records, supplier catalogs and production forms

> [!WARNING]
> **Status: Legacy.** Recovered Windows desktop source for local evaluation.

### Overview

A Windows desktop program for a small warehouse or production area. In the supplier form, operators choose a supplier and a product from the MySQL catalog and can assemble a list of items on screen. Separate modules define stock receipts and issues, stock status, and maintenance of products, warehouses and counterparties.

### Features

- **Navegador → Almacen → Master de proveedores** lists suppliers by code or name and products by name. **Agregar** adds the chosen product to the list. **Cancelar** clears the form. The archived **Aceptar** handler is empty.
- **Orden de produccion**, **Trabajo en mesas** and **Trabajo en marmitas** appear directly under Almacen. The archived views show their fields and buttons, but their initial-update methods only call the base view and do not start a production calculation or save.
- Once installed, `almacen.dll` adds **Almacen → Entrada**, **Salida** and **Estado**. Entrada builds a receipt with supplier, products, lots and quantities. Salida builds an issue with destination and quantities. Estado lists the warehouse stock state.
- `miselaneos.dll` adds **Micelaneos → Productos**, **Terceros** and **Almacenes** for those catalogs. `Administrador.dll` adds **Administrador → Usuarios** for accounts and groups when the user’s group passes its access rule. These optional modules are discovered through the application’s `Addins` registry entries. The local demonstration leaves them unregistered.

### Requirements

Test environment: Windows 11 Pro build 26300, Visual Studio Community 18.11.4 with C++ Desktop Development, MFC and MSVC 14.51.36263 (v145), Windows SDK 10.0.26100.0, MSBuild 18.11.1.51303, PowerShell 7.6.9, Docker Engine 29.9.2 and Compose 5.6.1. Use MySQL 5.7.44 for the demonstration and the included MySQL 5.0.16 Win32 client SDK for the build.

The five own libraries come from the closest historical common-library tree recovered alongside the April 2007 application. The October 16, 2006 source supplies the Componentes overload used to recalculate form scrolling. The archived Aldia helper was absent from the recovered library. The desktop retains the needed InstallPath registration in MainFrm.

### Getting started

Use Developer PowerShell. The archived Win32 MySQL SDK and import library are included under vendor/mysql-sdk/. The exact third-party source files are already part of this commit. Their notices and hashes are included.

```powershell
$sdk = (Resolve-Path ./vendor/mysql-sdk).Path
msbuild gestion-almacen-administracion.sln /t:Rebuild /m:3 /nr:false /nologo /p:Configuration=Release /p:Platform=Win32 /p:PreferredToolArchitecture=x64 "/p:MySqlSdkDir=$sdk"
Copy-Item "$sdk/libmysql.dll" bin/Release/
```

### Usage

On a Windows test account without this program installed, start the database and use the launcher. In **Ingreso**, sign in as `consulta_demo` with the fictitious password `$env:ALMACEN_DEMO_PASSWORD`. Open **Master de proveedores**, choose **Proveedor Demo** and **Arroz demo**, then click **Agregar**. Close the desktop before the last command.

```powershell
$env:MYSQL_ROOT_PASSWORD = [guid]::NewGuid().ToString('N')
$env:ALMACEN_DEMO_PASSWORD = [guid]::NewGuid().ToString('N').Substring(0,12)
docker compose -f demo/compose.yaml up -d --wait
./demo/ProbarEscritorio.ps1
docker compose -f demo/compose.yaml down --volumes
Remove-Item Env:MYSQL_ROOT_PASSWORD,Env:ALMACEN_DEMO_PASSWORD
```

### Layout

`src/Template/Template.cpp` starts the program. `src/Template/MasterProveedoresView.cpp` queries the catalogs and manages the on-screen list. `src/almacen/`, `src/miselaneos/` and `src/Administrador/` contain the module projects. `src/appt/` supplies application settings. `vendor/` contains the recovered common projects. `compat/` supplies the Windows theme header bridge. `demo/` holds table definitions and invented data. `docs/media/` contains the test captures.

### Verification

The recorded automation used dynamic loopback ports and the same fictional schema. The documented PowerShell launcher uses the separate Compose recipe.

On November 19, 2026 three exports of the earlier reconstruction ran the build command `msbuild gestion-almacen-administracion.sln /t:Rebuild /m:3 /nr:false /nologo /p:Configuration=Release /p:Platform=Win32 /p:PreferredToolArchitecture=x64 "/p:MySqlSdkDir=$sdk"` on Windows 11 and connected to disposable MySQL 5.7.44 on loopback. After signing in, Master de proveedores read both catalogs and added one fictional product to the form. The archived Accept button does not save the list. The other modules were built and not exercised. The screenshots come from a separate run of the earlier reconstruction using the fictional sample schema.

### Screenshots

![Fictional product added to the supplier form](docs/media/supplier-catalog.png)

![Selecting the fictional supplier and adding a product](docs/media/supplier-catalog.gif)

### History

April 11, 2007, recovered desktop source snapshot, with build and dependency notes added on November 17, 2026 and the bilingual catalog walkthrough on November 18, 2026. The source date came from the warehouse archive and was recorded at noon UTC. The 2026 reconstruction records the bilingual README and build exclusions in the initial tree. It adds the v145 solution and local fixture, leaves the original project files alongside it and turns off the old product activation by default.

### Support

Use Issues with the commit, Windows version and build error or steps using the fictional fixture.

### Contributing

Submit small, reproducible changes with the affected module and a test command.

### License

Own code uses the [MIT License](LICENSE). See the [third-party notices](THIRD-PARTY-NOTICES.md) for external files.

---

## Español


Aplicación legada para Windows con registros de almacén, catálogos de proveedores y formularios de producción

> [!WARNING]
> **Estado: Legado.** Código de escritorio recuperado para evaluación local.

### Descripción general

Programa de escritorio para un almacén o área de producción. En el formulario de proveedores, el operador escoge un proveedor y un producto del catálogo MySQL y puede preparar una lista en pantalla. Hay módulos separados de entradas, salidas, existencias y mantenimiento de productos, almacenes y terceros.

### Funciones

- **Navegador → Almacen → Master de proveedores** muestra proveedores por código o nombre y productos por nombre. **Agregar** lleva el producto a la lista. **Cancelar** limpia el formulario. El controlador de **Aceptar** está vacío.
- **Orden de produccion**, **Trabajo en mesas** y **Trabajo en marmitas** aparecen directamente en Almacen. El respaldo trae sus campos y botones. La inicialización se limita a la vista base y no pone en marcha un cálculo ni un guardado de producción.
- Al instalar `almacen.dll` aparecen **Almacen → Entrada**, **Salida** y **Estado**. Entrada prepara una recepción con proveedor, productos, lotes y cantidades. Salida prepara un egreso con destino y cantidades. Estado muestra las existencias.
- `miselaneos.dll` agrega **Micelaneos → Productos**, **Terceros** y **Almacenes** para consultar y mantener catálogos. `Administrador.dll` agrega **Administrador → Usuarios** para las cuentas y grupos si el usuario cumple el permiso. El escritorio encuentra los módulos instalados en las claves `Addins`. La demostración los deja sin registrar.

### Requisitos

Entorno de prueba: Windows 11 Pro compilación 26300, Visual Studio Community 18.11.4 con Desarrollo de escritorio en C++, MFC y MSVC 14.51.36263 (v145), Windows SDK 10.0.26100.0, MSBuild 18.11.1.51303, PowerShell 7.6.9, Docker Engine 29.9.2 y Compose 5.6.1. La demostración usa MySQL 5.7.44 y la compilación usa el cliente Win32 MySQL 5.0.16 incluido.

Las cinco librerías propias vienen del árbol histórico de fuentes comunes más cercano recuperado para la aplicación de abril de 2007. El respaldo del 16 de octubre de 2006 aporta la sobrecarga de Componentes que recalcula el desplazamiento de los formularios. La biblioteca recuperada carecía de Aldia. El escritorio conserva el registro de InstallPath en MainFrm.

### Cómo empezar

Usa Developer PowerShell. El SDK Win32 MySQL archivado y su biblioteca de enlace están en vendor/mysql-sdk/. Las fuentes de terceros exactas ya forman parte de este commit. Se incluyen sus avisos y hashes.

```powershell
$sdk = (Resolve-Path ./vendor/mysql-sdk).Path
msbuild gestion-almacen-administracion.sln /t:Rebuild /m:3 /nr:false /nologo /p:Configuration=Release /p:Platform=Win32 /p:PreferredToolArchitecture=x64 "/p:MySqlSdkDir=$sdk"
Copy-Item "$sdk/libmysql.dll" bin/Release/
```

### Uso

En una cuenta de Windows de prueba sin este programa instalado, inicia la base y ejecuta el lanzador. En **Ingreso**, usa `consulta_demo` y la contraseña ficticia `$env:ALMACEN_DEMO_PASSWORD`. Abre **Master de proveedores**, selecciona **Proveedor Demo** y **Arroz demo** y pulsa **Agregar**. Cierra el escritorio antes del último comando.

```powershell
$env:MYSQL_ROOT_PASSWORD = [guid]::NewGuid().ToString('N')
$env:ALMACEN_DEMO_PASSWORD = [guid]::NewGuid().ToString('N').Substring(0,12)
docker compose -f demo/compose.yaml up -d --wait
./demo/ProbarEscritorio.ps1
docker compose -f demo/compose.yaml down --volumes
Remove-Item Env:MYSQL_ROOT_PASSWORD,Env:ALMACEN_DEMO_PASSWORD
```

### Estructura

`src/Template/Template.cpp` inicia el programa. `src/Template/MasterProveedoresView.cpp` consulta los catálogos y maneja la lista en pantalla. `src/almacen/`, `src/miselaneos/` y `src/Administrador/` contienen los módulos. `src/appt/` configura la aplicación. `vendor/` contiene los proyectos comunes. `compat/` adapta el encabezado de temas de Windows. `demo/` guarda las tablas y los datos inventados. `docs/media/` contiene las capturas de prueba.

### Verificación

La automatización registrada usó puertos dinámicos en la interfaz local y el mismo esquema ficticio. El lanzador de PowerShell de la guía usa la receta de Compose por separado.

El 19 de noviembre de 2026 se compilaron tres copias de la reconstrucción anterior con `msbuild gestion-almacen-administracion.sln /t:Rebuild /m:3 /nr:false /nologo /p:Configuration=Release /p:Platform=Win32 /p:PreferredToolArchitecture=x64 "/p:MySqlSdkDir=$sdk"` en Windows 11. Usó un MySQL 5.7.44 desechable en loopback. Después de iniciar sesión, Master de proveedores leyó ambos catálogos y agregó un producto ficticio al formulario. El botón Aceptar archivado carece de guardado. Los otros módulos se compilaron y quedaron fuera de la prueba. Las capturas provienen de una ejecución separada de la reconstrucción anterior con el esquema ficticio de ejemplo.

### Capturas

![Producto ficticio agregado al formulario de proveedores](docs/media/supplier-catalog.png)

![Selección del proveedor ficticio y adición de un producto](docs/media/supplier-catalog.gif)

### Historial

11 de abril de 2007, fuentes de escritorio recuperadas, con notas de compilación y dependencias agregadas el 17 de noviembre de 2026 y el recorrido bilingüe por el catálogo el 18 de noviembre de 2026. La fecha de fuentes procede del respaldo de almacén y se registró al mediodía UTC. La reconstrucción de 2026 registra el README bilingüe y las exclusiones en el árbol inicial. Agrega la solución v145 y los datos de prueba, conserva los proyectos originales al lado y desactiva la activación antigua por defecto.

### Soporte

Usa Issues e indica el commit, la versión de Windows y el error de compilación o los pasos hechos con la demostración ficticia.

### Contribuir

Propón cambios reproducibles e indica el módulo y el comando de prueba.

### Licencia

El código propio usa la [licencia MIT](LICENSE). Consulta los [avisos de terceros](THIRD-PARTY-NOTICES.md) para los archivos externos.
