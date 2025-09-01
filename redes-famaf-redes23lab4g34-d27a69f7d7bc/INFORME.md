# Informe laboratorio 4. Red

## Integrantes:
- Troiano, santiago
- Lihuen, bartoli
- Cedron, cesar

## Introduccion
En este laboratorio vamos a analizar mediante el simulador de eventos discretos OMNET, una red, en particular una red con 8 nodos, para entender algoritmos de enrutamiento.

![ImagenIntro](imagenes/imagenintro.jpg)

Cada nodo, como se ve en la imagen, cuenta con una app(capa de aplicacion). Esta es la encargada de generar paquetes y en el caso de ser el nodo destino, de recibirlos.

Tambien cada nodo tiene una capa de transporte. La capa de transporte se encarga de, o recibir paquetes de la capa de aplicacion y enviarlos, o recibir paquetes de otros nodos y decidir si enviarlos a la propia capa de aplicacion(En el caso de ser el nodo destino) o enviarlos a otro nodo vecino.


## Parte analisis
En esta primera parte, tenemos que analizar 2 casos, con el algoritmo de enrutamiento que nos dio la catedra. Este algoritmo consiste en enviar por la puerta 0 los paquetes. Si sos un nodo y estas mirando hacia afuera, lo envias hacia la derecha.

	Caso 1) Se deberá correr el modelo con las fuentes de tráfico configuradas (node[0] y
	node[2] transmitiendo datos a node[5]) y estudiar las métricas tomadas. ¿Qué
	métricas se obtienen? ¿Cómo es el uso de los recursos de la red? ¿Se puede mejorar?
### Respuesta Caso 1
Las metricas obtenidas son las siguientes:
Imagen de Ocupacion de bufferes


![ImagenCaso1](imagenes/C1BufferOccupation.png)

Imagen de Delay en el nodo destino


![ImagenCaso1Delay](imagenes/C1DelayN5.png)


En la imagen de la ocupacion de los buffer, podemos observar una congestion clara y evidente en el nodo 0.
En cuanto al delay, todavia no podemos sacar conclusiones porque no tenemos con que compararlo.
Al ver la simulacion correr, se puede observar claramente que se puede mejorar, porque los paquetes del nodo 2 se estan enviando por un camino largo, y que pasa por el camino de otro nodo, cuando enrealidad tiene 1 camino mas corto y que no generaria congestion en el nodo 0.


---------------------	
	Caso 2) Asuma ahora que todos los nodos (0,1,2,3,4,6,7,8) generan tráfico hacia el
	node[5] con packetByteSize e interArrivalTime idénticos entre todos los nodos.
	Explore y determine a partir de qué valor de interArrivalTime se puede garantizar un
	equilibrio o estabilidad en la red. Justifique.

### Respuesta caso 2


Imagen de Ocupacion de buffers 


![ImagenCaso2](imagenes/C2BufferOcupation.png)

Podemos observar que el nodo 4 no tiene casi carga en los bufer debido a que solo le llegan los paquetes que su capa de aplicacion genera.



Imagen de delay en el nodo destino


![ImagenCaso2Delay](imagenes/c2DelayN5.png)
	

Teoricamente, este delay deberia ser muy grande debido a que para los paquetes creados en el nodo 4, debe dar mucha vuelta para llegar hasta el nodo 5, por el camino literalmente mas largo que existe.


	

## Parte Diseño

### Algoritmo Mejorado Explicacion
	Se asume topologia de anillo y que los nodos estan ordenados consecutivamente (0,1,2,3,4,5,6,7,...,n,0)

     El algoritmo mejorado lo que hace es, al principio, enviar un paquete de diferente categoria a los paquetes de informacion, y este se encarga de recolectar la informacion de la cantidad de nodos en la red. Esto lo hace enviandolo hacia la derecha (Como el algoritmo dado por la catedra), y enviandoselo a si mismo. El paquete tiene un contador de saltos. 

     Con esta informacion, luego puede elegir cual es la ruta mas rapida, haciendo

	 La distancia a izquierda es calculada como: (destino - fuente) % cantidad de nodos
	 La distancia a derecha es calculada como: cantidad de nodos - distancia a izquierda

	 Se toma la distancia mas corta para enviar los paquetes. 
	 En el caso de ser iguales las distancias, se alterna, para distribuir cargas.
## Preguntas

1. Evalúe y compare su estrategia con los casos 1 y 2 de la tarea de análisis . ¿Cuánto
mejoran las métricas? ¿Por qué? ¿Hay loops de enrutamiento? Más allá de lo que llegó
a implementar en el simulador, ¿Ve alguna manera de mejorar más aún su diseño?

### Caso1

Imagen ocupacion buferes


![ImagenAMCaso1](imagenes/AMC1BufferOcupation.png)

Aqui, en comparacion con el algoritmo dado por la catedra, podemos observar que la congestion en el nodo 0 ya es nula, porque el nodo 2 encontro un camino mas corto y que no pasa por el nodo 0.
Puede parecer mas grande, pero notese los numeros de la escala. Aqui el maximo es 10. En el maximo de la imagen del Caso 1 del algoritmo dado por la catedra, el maximo es de 200.



Imagen Delay


![ImagenAMCAso1Delay](imagenes/AMCaso1DelayNode5.png)


En el caso del delay, podemos observar que disminuye drasticamente, quitandole una cifra entera. El delay en el primer caso con el primer algoritmo llegaba a tope de 100, y el tope de este algoritmo es de 12.
Osea que el algoritmo de la catedra es aproximadamente 10 veces mas lento que este algoritmo mejorado. 



### Caso2


![ImagenAMCaso2](imagenes/AMC2BufferOcupation.png)


En este caso, el cambio que podemos observar es en los nodos 4 y 6, que son los mas cercanos a el nodo destino 5. En la primera parte, el nodo 4 no presentaba mucha congestion. Esto es porque el nodo 4 es el nodo mas cercano al destino enviando a la izquierda, y con el algoritmo de la catedra, al destino le llegaban enviado a la derecha. Por lo que el mayor cuello de botella sucedia en el nodo 6. En este caso, las cargas son distribuidas entre el nodo 4 y 6 y llegaban mas equitativamente desde izquierda/derecha al nodo destino 5. 

Cabe aclarar que el grafico, el nodo 4 es la linea roja de mas arriba. Las 2 lineas que menos crecen son el nodo 1, el buffer de su puerta 1 y de su puerta 2. Esto es debido a que el nodo 1 esta a una distancia en la cual enviar por derecha o por izquierda es la misma distancia. La decision que toma nuestro algoritmo para este caso es alternar los paquetes.



![ImagenAMCaso1](imagenes/AMCaso2DelayNode5.png)


En el caso de la demora, podemos notar que disminuye un poco con el algoritmo. Sinceramente pense que iba a disminuir mas, no tanto como la disminucion en demora del primer caso, pero si la mitad. Pero disminuir disminuye.

## Conclusiones

En el caso 2 como el algoritmo de enrutamiento provisto por la catedra envia todos los paquetes hacia el lado derecho, se puede observar que el ultimo nodo antes de llegar al destino llega a tener (n-1) cantidad de paquetes para enviar al nodo destino, en donde n es la cantidad de nodos en la topologia de anillo. (Tenemos 1 destino y el resto generan, por eso n-1)

En el algoritmo mejorado, esta carga seria distribuida, (n-1)/2 llegarian enviandose a la izquierda y (n-1)/2 llegarian enviandose hacia la derecha.
Esto hace que se reduzca mucho la congestion, pues se distribuye en 2 nodos envez de todo en 1.



## Discusiones

Algo que se podria mejorar este algoritmo es enviar como mensaje en el paquete de reconocimiento la capacidad de transmision de cada nodo, para agregarle una caracteristica a la distancia y decidir a partir de ese conocimiento hacia donde enviar. En este proyecto no es necesario porque asumimos que todos tienen la misma capacidad (1Mbps), pero en el caso de una red real con topologia de anillo en el que no se sabe ese dato, podria ser un buen agregado para mejorar el algoritmo propuesto. Por ejemplo si el lado izquierdo es el triple de rapido, cada tanto podrian enviarse paquetes para el lado izquierdo, aunque la "distancia" (Cantidad de nodos) sea mayor.

Una idea para implementar un algoritmo para una red con una topologia mas general (No solo red de anillo), es enviar un paquete de reconocimiento en forma de inundacion, y ir almacenando los datos de paquetes que no habian llegado antes en algun tipo de estructura. Con esta informacion se deberia crear un grafo o una serie de rutas, y luego elegirse un algoritmo que busque el camino mas eficiente desde cada sitio origen hasta el nodo destino.








## Fuentes:

- https://colab.research.google.com/drive/1_uT3BfnePUV1L-NAM0qmzWjLNb4xTUsB?usp=sharing  Para los graficos (Utilizado con algunas modificaciones)
- Clases teoricas de "Redes y sistemas distribuidos" de famaf (Filminas).

Libros de los cuales se saca la informacion de dicha clase:
- Kurose Ross, Redes de computadoras, 7ma edicion
- Tanenbaum, Redes de computadoras, 5ta edicion
