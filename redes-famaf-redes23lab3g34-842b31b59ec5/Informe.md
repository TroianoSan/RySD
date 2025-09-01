
# Laboratorio 3: Transporte.

## Integrantes: 
 - Santiago Troiano
 
## Parte Analisis.

Experimentos y Preguntas.
Responda y justifique

1. ¿Qué diferencia observa entre el caso de estudio 1 y 2? ¿Cuál es la fuente limitante en
cada uno? Investigue sobre la diferencia entre control de flujo y control de congestión
(ver Figura 6-22 del libro Tanenbaum).


Parte Diseno:
Experimentos y Preguntas
Utilice los mismos parámetros de los experimentos de la tarea 1, genere las curvas necesarias,
y responda:
1. ¿Cómo cree que se comporta su algoritmo de control de flujo y congestión4? ¿Funciona
para el caso de estudio 1 y 2 por igual? ¿Por qué?


## Introduccion.

Al comienzo del proyecto, tenemos un nodo "Generator" y un nodo "Sink". El nodo Generator se encarga de generar, y el nodo Sink se encarga de recibir los ----datos---- generados por Generator. 

En la primera parte de este proyecto, modificamos esto y Generator se convierte en "Nodo Tx"(T de transporte) y Sink se convierte en "Nodo Rx" (R De Receptor).

En un principio, nunca se conectaron directamente, en el medio hay una "Queue"(Cola). 

![LabInicio](Imagenes/InicioLab.png)


NodeTx.
Este, por adentro, tiene 2 submodulos que lo componen. Un Generador, y una Queue.

El generador, como su nombre indica, genera paquetes cada cierta cantidad de tiempo. Esto depende de un parametro. "generationInterval"

Queue,  se encarga de almacenar paquetes y enviarlos hacia una Queue intermedia, que luego se dirigira hacia NodeRx.


NodeRx.

Este, por adentro, tiene 2 submodulos, "Sink" Que se encarga de recibir paquetes, y "Queue" que se encarga de recibir los paquetes y almacenarlos en un buffer hasta que el consumidor los consuma, es decir, los mande a la capa de aplicacion. Si este buffer se llena, los paquetes empiezan a ser descartados.


Queue:
Esta es una cola intermedia.
Cuenta con un buffer para almacenar los paquetes cuando le llegan a mas velocidad de la que los puede mandar y que cuando se llena, la cola descarta los nuevos paquetes que van llegando.


#### Parametros:

" generationInterval ": Esto indica cada cuanto tiempo se genera un paquete. 

" packetByteSize " : Este parametro indica el tamano de paquete.

" bufferSize " : Este parametro indica el tamano del buffer. Como tenemos 3 Queue, tenemos 3 bufferSize diferentes. (Aunque podemos ponerlos en el mismo valor)


En el archivo .ini se defininen los valores de esos parametros.

los bufferSize hay 3.
NodeTx.bufferSize = 2000000 (Algun numero alto)
queue.bufferSize = 200
NodeRx.bufferSize = 200

generationInterval = Exponential(ParExponential) , donde ParExponential es un valor entre 0.1 y 1.(Lo vamos variando para los experimentos)

## Etapa Analisis.

Vamos a evaluar 2 casos de estudio.

Caso de estudio 1:

- NodeTx -> Queue : datarate = 1 Mbps y delay = 100 us 
- Queue a NodeRx : datarate = 1 Mbps y delay = 100us
- Queue a Sink : datarate 0.5 Mbps


Caso de estudio 2:

- NodeTx -> Queue : datarate = 1 Mbps y delay = 100 us 
- Queue a NodeRx : datarate = 0.5 Mbps y delay = 100us
- Queue a Sink : datarate 1 Mbps

Aparte de esto, se nos pide variar el parametro " generationInterval ", entre exponential(0.1) y exponential(1).

Se comenzo eligiendo Exp(0.1), Exp(1) y Exp(0.5). Al hacer esto podemos observar que Exp(0.5) y Exp(1) eran parecidos, entonces se hizo Exp(0.3), y al ser tambien relativamente similar, se hizo Exp(0.2).
Con esto, elegimos como objeto de estudio Exp(0.1), Exp(0.2) y Exp(0.3).




... Graficos  caso 1 ...

Exponential(0.1)

![BufferesCaso1, Exp 0.1](Imagenes/BufferCaso1Exp01.png)
![Generados,Usados](Imagenes/Caso1Exp01GenUsados.png)

Exponential(0.2)

![BufferesCaso1, Exp 0.2](Imagenes/BufferCaso1Exp02.png)
![Generados,Usados](Imagenes/Caso1Exp02GenUsados.png)

Exponential(0.3)

![BufferesCaso1, Exp 0.3](Imagenes/BufferCaso1Exp03.png)
![Generados,Usados](Imagenes/Caso1Exp03GenUsados.png)

Exponential(0.5)

![BufferesCaso1, Exp 0.5](Imagenes/BufferCaso1Exp05.png)
![Generados,Usados](Imagenes/Caso1Exp05GenUsados.png)


Lo que podemos ver aca es, por un lado, en el caso de los packetes generados/usados, en Exponential(0.1), hay un desbalance muy grande, pero ya en Exponential(0.2), eso se iguala, y luego sigue teniendo la misma forma pero con valores cada vez menores.
Por el lado de los bufferes, vemos que, en Exponential(0.1), se acumulan muchos paquetes en la Cola de NodeRx, pues Queue a Sink tiene una tasa de bits equivalente a la mitad de la tasa de transmision a la cual le llegan esos paquetes.
Luego, conforme aumentamos el parametro de Exponential(ParExponential), podemos observar que la cantidad de paquetes en los bufferes de la cola se va estabilizando.

... Graficos  caso 2 ...

Exponential(0.1)

![BufferesCaso1, Exp 0.1](Imagenes/BufferCaso2Exp01.png)
![Generados,Usados](Imagenes/Caso2Exp01GenUsados.png)

Exponential(0.2)

![BufferesCaso1, Exp 0.2](Imagenes/BufferCaso2Exp02.png)
![Generados,Usados](Imagenes/Caso2Exp02GenUsados.png)

Exponential(0.3)

![BufferesCaso1, Exp 0.3](Imagenes/BufferCaso2Exp03.png)
![Generados,Usados](Imagenes/Caso2Exp03GenUsados.png)


Aqui podemos observar un comportamiento similar al caso anterior, pero en vez de acumularse los paquetes en la cola de NodeRx, los paquetes se acumulan en la cola de Queue (La cola intermedia).
Luego, al aumentar "ParExponential", los valores se van estabilizando.

Una aclaracion es que en los 2 casos, en ParExponential = 0.1, las Queue se llenan, y por ende empiezan a perder paquetes.

## Flujo y Congestion
El objetivo de un algoritmo de control de flujo se enfoca en regular el flujo de datos entre un emisor y un receptor para evitar que el receptor se sature o se vea abrumado por una cantidad excesiva de datos.

y El objetivo de un algoritmo de control de congestion es evitar la congestion en una red, donde hay multiples nodos y enlaces involucrados en la transmision de datos.

## Tarea Diseño.

En esta parte del proyecto,  se nos pide modificar a nodeTx y nodeRx, y definir un modulo para cada una de sus queues, el cual se llamaran TransportTx y TransportRx respectivamente.Tambien se nos pide añadir una segunda queue para que puedan enviarse mensajes de feedback para alertar al nodo transmisor si es que se esta produciendo una congestion en alguno de los buffers.

El proposito de estos mensajes de feedback es que manden informacion util para poder solucionar el problema de congestion en los buffer.

La decision de diseño tomada es que, cuando los bufferes se encuentren 70% llenos, se envie un paquete de alerta, que indique a NodeTx que debe reducir la cantidad de paquetes que esta enviando. Cuando pasa esto, a la cantidad de tiempo en la cual se enviaban paquetes aumenta.

Si esa cantidad de tiempo era serviceTime, entonces la nueva cantidad de tiempo es : " serviceTime + (serviceTime*msgDelay)". Esta seteado actualmente que msgDelay es 0.0 y aumenta 1.5 por cada mensaje de alerta enviado, pero en un principio se fueron probando diferentes valores(De aumento).

Con los conceptos del apartado anterior, este algoritmo seria de control de flujo. Aunque tambien ayudaria a evitar la congestion en los nodos de esta red, tengo entendido que control de congestion suele hacer referencia a redes mas amplias(+ de un nodo intermedio) que con la que se esta trabajando actualmente.

## Analisis Diseño.

Caso 1 Diseño.

Exponential(0.1)

![BuferesCaso1 Diseno](Imagenes/DisenoCaso1Exp01.png)

Podemos ver que en este caso, el buffer que antes se llenaba, el de nodeRx, se mantiene a niveles mas bajos de su tamaño maximo. Esto significa que no hubo perdida de paquetes. Por otro lado, los paquetes generados se acumulan en el bufer del transmisor, que su capacidad maxima estaba seteada desde un principio en un valor muy elevado, por lo que la perdida de paquetes no ocurre.

Caso 2 Diseño.

Exponential(0.1).

![BuferesCaso2 Diseno](Imagenes/DisenoCaso2Exp01.png)


Lo que podemos observar es que el buffer de Queue, que en el caso anterior se congestionaba y provocaba perdida de paquetes, aqui se mantiene a niveles menores de su capacidad maxima, por lo cual se soluciona la perdida de paquetes. Como en el caso anterior, se acumulan en el bufer del transmisor.

Carga Util

Este grafico tiene varios casos de Carga Util. El grafico esta hecho con los ParExponential = [ 0.1 , 0.2, 0.3, 0,5, 1]

![Carga Util](Imagenes/CargaUtilDiseno.png)



## Fuentes

- https://omnetpp.org/documentation/



































