# INFORME

## Preguntas planteadas:

1.- Que estrategias existen para poder implementar este mismo servidor pero con capacidad de atender multiples clientes simultaneamente? investigue y responda brevemente que cambios serian necesario en el diseno del codigo.

2.- Pruebe ejecutar el servidor en una maquina del laboratorio, mientras utiliza el cliente desde otra, hacia la ip de la maquina servidor. Que diferencia hay si se corre el servidor desde la IP "Localhost", "127.0.0.1"
o la ip "0.0.0.0"


1.- 
Para implementar un servidor que pueda atender multiples clientes simultaneamente, hay 4 formas comunmente usadas: "Hilos", "Procesos", "Seleccion" y "Eventos"

""" [CopyPaste de internet entre""""""]

Hilos: Una estrategia común es utilizar hilos para manejar las conexiones entrantes de clientes. En este enfoque, se crea un hilo separado para cada conexión entrante y el servidor puede manejar varias conexiones de forma simultánea. El servidor principal crea un hilo para cada conexión entrante y delega la tarea de manejar esa conexión al hilo correspondiente. Esta estrategia puede ser eficiente para manejar un número moderado de clientes.

Procesos: Una alternativa a la estrategia de hilos es utilizar procesos. En este enfoque, el servidor principal crea un proceso separado para cada conexión entrante. Cada proceso es independiente y puede manejar una conexión entrante de forma simultánea. Este enfoque puede ser más escalable que el uso de hilos, pero puede tener un mayor costo en términos de recursos del sistema.

Selección: Otra estrategia común es utilizar la función de selección ("select") del sistema operativo. En este enfoque, el servidor principal monitorea varias conexiones de forma simultánea utilizando una sola llamada al sistema operativo. Cuando una conexión tiene datos disponibles para leer o escribir, el servidor puede manejar esa conexión de forma adecuada. Este enfoque es eficiente en términos de recursos del sistema y puede ser escalable.

Eventos: Una estrategia más moderna es utilizar un modelo basado en eventos. En este enfoque, el servidor principal utiliza un bucle de eventos para manejar todas las conexiones entrantes. Cuando se recibe un evento (como un paquete de datos de un cliente), se activa una función de manejo de eventos que maneja la conexión adecuada. Este enfoque es muy escalable y puede manejar un gran número de conexiones.

""" [CopyPaste de internet entre """ ""]

En particular, nosotros implementamos "Hilos". O 'threading'. Para agregar la funcionalidad de multiples clientes con hilos, Basta con agregar la libreria Threading de python y por cada cliente que acepte el servidor, crear un hilo (threading.Thread(Funcion,Args)) que llame a una nueva funcion(Definida por nosotros), que se encarga de manejar la coneccion (Crear el objeto connection y llamarlo)

2.- 
Si el servidor se ejecuta en "Localhost" o "127.0.0.1", solo podra recibir conexiones desde la misma maquina en la que se esta ejecutando. Esto se debe a que "Localhost" y 127.0.0.1" se refieren a la direccion IP de la misma maquina. Entonces, cualquier cliente que intente conectarse desde otro lugar que no sea la maquina propia, no podra hacerlo.

Si el servidor se ejecuta en una direccion IP especifica que no sea "Localhost" y 127.0.0.1", solo podra recibir conexiones desde esa direccion IP. Por lo tanto, cualquier cliente que intente conectarse al servidor desde otra direccion IP no podra hacerlo.

Si el servidor se ejecuta en la direccion IP "0.0.0.0", escuchara en todas las interfaces de red de la maquina. Esto significa que podra recibir conexiones desde cualquier direccion IP, ya sea desde la propia maquina o desde otras maquinas de la red. Por ende, es una buena opcion si se desea que el servidor sea accesible desde cualquier lugar.

Resumiendo, la diferencia principal entre ejecutar al servidor en "localhost", "127.0.0.1" o "0.0.0.0" es a que direcciones IP esta escuchando el servidor y, por lo tanto, desde donde se pueden establecer conexiones. Si se desea que el servidor sea accesible desde otras mquinas de la red, debe ejecturase en la direccion IP "0.0.0.0"



## Estructuracion del servidor:

El servidor es iniciado y escucha mediante un socket con el metodo .listen

Cuando una request del cliente entra, el server la acepta y se crea un thread para manejar esa coneccion. Esto ocurre si y solo si la cantidad de clientes conectados es menor a 8(self.maxthread). En el caso de que haya 8 clientes conectados, el server deja en 'espera' hasta a 8(self.maxthread) clientes mas.

Luego, en el thread, un objeto de clase connection es creado y este se encarga de manejar la coneccion entre el cliente y el servidor mediante una llamada a (Instancia Connection).handle()

El objeto connection implementa el protocolo HFTP definido por la catedra (La parte del servidor).

Tiene 4 funciones basicas:                                                                                  
get_file_listing()[Envia al cliente una lista con todos los archivos en el directorio del servidor]         
                                                                                                            
get_metadata(filename)[Devuelve el tamano de 'filename' en cantidad de bytes]                               
                                                                                                            
get_slice(filename, offset, size) [Pretende obtener una parte de 'filename' de tamano 'size'
 a partir de  'offset', si se cumplen las condiciones]                                                                    |
                                                                                                            
quit() [Termina la coneccion]                                                                               
                                                                                                            
Luego tambien hay 2 funciones de comunicacion con el cliente                                                
                                                                                                            
_recv [Para recibir datos]                                                                                  
                                                                                                            
_send [Para enviar datos]                                                                                   
                                                                                                            
Y 2 funciones de ayuda para comprender esos datos                                                           
                                                                                                            
read_line [Espera datos hasta un EOL, Devuelve una linea enviada por el cliente]                            
                                                                                                            
interp_request [Interpreta la linea enviada por el cliente para realizar la accion correspodiente]          
                                                                                                            
Y principalmente, la funcion que se encarga de usar el resto:                                               
handle[Atiende eventos de la coneccion hasta que se termina, usando el resto de funciones]                  

Aclaraciones :
-Podria envez de decirse funcion, decir "Metodo", que seria una funcion que pertenece a un objeto, en este caso connection
-En connection tambien esta Init para inicializar la instancia de objeto. 


## Camino del lab.

Se empezo el laboratorio leyendo la consigna y haciendo un esquema en una hoja. Con el esquema de la estructura se anotaron las dudas
que surgian de implementacion o de preguntas que surgian al verlo. Con la informacion recolectada, el proceso de implementacion fue 
relativamente sencillo, aunque hubo algunos bugs que debieron ser solucionados y una parte que fue claramente mas compleja que el resto.
A continuacion, una recreacion virtual de la hoja con el esquema/preguntas y el proceso de pensamiento realizado al construir el lab:

La parte del servidor.py fue sacada sencillamente de https://www.techwithtim.net/tutorials/socket-programming/ Donde explicaban como hacer
un servidor con multiples clientes. La primera version de servidor.py salio del codigo. Luego se fueron agregando mejoras mas al final del proyecto.

La parte de connection fue pensada de la siguiente manera.
El codigo empezaba con un Def init y Def handle. En la hoja boceto fue escrito esto:


"""

Mientras este conectado, handle deberia recibir comandos y buscar que se ejecute dicha accion.
Primera estructura aproximada:
msg = comando_de_usuario.

If msg = quit
    self.connected = false.
Else if msg = get_file_listing() then GOTO 1.-Def get_file_listing
Else if msg = get_metadata() then GOTO 2.-Def get_metadata
Else if msg = get_slice() then GOTO 3.- Def get_slice()
else if msg = quit() then GOTO 4.- quit() //
else if msg != anteriores cosas then ...?
...
Preg planteadas respecto a lo anterior:
Como obtengo el comando? RECV / SEND   // Esto enrealidad fue de lo ultimo planteado en la hoja, despues de pensar las func dadas por la catedra
Como analizo el msg(string)?
Como separo los comandos?
...
1.- get_file_listing ... Como busco files que hay en un directorio en python?
(Haciendo la busqueda de la pregunta anterior, de lo primero que te sale es que hay una funcion listdir en el modulo os).
[] IMAGEN 1

Diria que luego lo mas intuitivo despues de leer eso seria buscar en la documentacion de modulo OS
https://docs.python.org/es/3.10/library/os.html 
https://www.codigopiton.com/como-listar-archivos-de-carpeta-en-python/  //Aqui hay una implementacion muy similar a la hecha


2.- get_metadata (filename) ...
Recibo un filename.
Devuelvo su tamano en bytes... " Como averiguo el tamano de un file en python? " --> https://docs.python.org/3/library/os.path.html#module-os.path
... y si no existe el archivo?


3.- get_slice(filenmae)
Hay que encontrar el archivo. Como?
Hay que convertirlo a bytes para posicionarse en offset. Como?

offset < size  --> pre? 

4.- quit()
Esto tambien estaba en el tutorial de python https://www.techwithtim.net/tutorials/socket-programming/ con el connected = true / connected = false if DISCONNECT_MESSAGE.

...

Def _recv (args)

def _send (args)


"""

(Haciendo la busqueda de la pregunta anterior, de lo primero que te sale es que hay una funcion listdir en el modulo os).
[] IMAGEN 1
Diria que luego lo mas intuitivo despues de leer eso seria buscar en la documentacion de modulo OS
https://docs.python.org/es/3.10/library/os.html 
https://www.codigopiton.com/como-listar-archivos-de-carpeta-en-python/  //Aqui hay una implementacion muy similar a la hecha
https://docs.python.org/3/library/os.path.html#module-os.path

Con esta informacion se implementaron 1.-) 2.-) y 3.-) (Lo basico, luego vinieron casos bordes/situaciones especiales)

La idea de quit fue sacada de  https://www.techwithtim.net/tutorials/socket-programming/ con el connected = true / connected = false if DISCONNECT_MESSAGE.

Una vez implementada estas funciones, la pregunta principal fue "Y como mandamos esta informacion al cliente"?  Y esta respuesta estaba en client.py con _recv y send. Estas funciones fueron copiadas y pegadas directamente del cliente y fueron realizadas algunas modificaciones. sacando lo usado de la libreria 'time'

Al haber leido recv y send de client, read_line tambien fue vista y utilizada, tambien sacando lo implementado que usaba la libreria time.

A la vez, fueron leido las constantes ya dadas en constants.py y se tuvo que pensar en donde meterlas. y con las preguntas realizadas, iban saliendo relativamente facil, generalmente eran casos especiales de las funciones, en las que algo salian mal. Por ejemplo: Hay una constante que se llama "File not found" y una de las preguntas era " Que pasa si no encontramos el archivo? (En get_metadata). Code_OK si todo sale bien. BAD_OFFSET si offset < size (Notese que enrealidad es offset + size < filesize, al principio se habia pensado algo intuitivo y similar, pero no necesariamente correcto. Cuando se supo(en get_metadata) que el tamano del archivo es una variable, se agrego a la pre. Antes se pensaba que el parametro size que se le pasaba era ya el tamano del archivo. Es importante plantearse siempre que lo que fue hecho es correcto. verificar premisas) ... etc. La constante mas dificil de saber donde meter fue INTERNAL_ERROR.
Tambien se vio los "ERROR MESSAGES" y se penso en usarlos como mensaje adicional al mandar el nro de la constant. Tambien habia un set VALID_CHARS que se uso para algun caso borde junto con un poco de investigacion de los 'set' en python.


Al punto de hacer todo esto, esta casi todo hecho menos la modificacion de handle. que se decidio hacer una funcion adicional que sea la que interprete el mensaje envez de en el mismo handle. Esto surgio de que al intentar hacerlo en el mismo handle, quedaba muy largo/ despues de tener read_line en el codigo, era mas visible en el while, solo guardar una linea en msg_lenght, que ahora que es rehecho el informe, me doy cuenta que un mejor nombre para esa variable seria request, y con esa variable llamar a la funcion que interpretaba ese mensaje o request.

interp_request fue una de las funciones mas complicadas de hacer. Principalmente porque no se conocia "match/case". Se penso/busco varias cosas, pero todo parecia muy complicado. La primera idea fue con ifs, como aparece en el handle de arriba, pero parecia que habia que hacer muchas cosas. Buscando realmente no fue encontrado mucho, y se busco bastante. Hasta que, procastinando en youtube aparecio esto en recomendados https://www.youtube.com/watch?v=PeJNU339WHc , que es un video explicando el match/case. Una vez entendido como funciona match case, la implementacion fue casi trivial.

Luego como fue extendido el periodo de entrega 2 dias, se agregaron algunas cosas en server.py (limitador de cantidad de threads y se arreglo un bug) el bug que habia era que no dejaba que haya mas de un cliente conectado. y en connection.py un try-except block(El profe dijo que era buena costumbre utilizarlos en aplicaciones de redes)

tambien fueron modificados server-test.py y client.py por una funcion deprecada de una libreria.















