Punto estrella

/////
mi idea: En python en especifico, hay una clase que son los 'bytes-like object'. A estos objetos se tiene permitido aplicar un metodo llamado .encode y otro metodo llamado .decode 
una posible aplicacion para que funcione los url con diferente tipo de codificado a utf-8 en python (como por ejemplo, big5, que permite acceder a urls con codificado chino)
podria ser en el metodo de Send, enviar los bytes-like object con .encode("big5") y decodificarlos con .decode("big5") en el metodo recv.
Se podria hacer una variable "FORMAT" que contenga el nombre del formato y pasar .encode(FORMAT)/.decode(FORMAT) (Format = utf-8 o =big5 o otro)
/////
Sacado de: https://www.youtube.com/watch?v=3QiPPX-KeSc

//// Investigacion de Cesar que lei y me parecio muy buena ////
Encoding
El "Encoding" es el procedimiento de asignar números a caracteres. Esto permite que los mismos puedan ser almacenados, trasmitidos y transformados mediante computadoras.

Unicode
Unicode es un estandar de "Encoding" (Siendo el mas extenso y completo en este esquema), que esta diseñado de manera que define cada caracter o simbolo mediante un nombre e 
identificador numérico, el llamado "code point". Unicode trata los caracteres de forma equivalente, lo que significa que se pueden mezclar en un mismo texto sin utilizar 
marcas o caracteres de control.

Punycode
El Punycode es una sintaxis que usa una cadena Unicode que puede ser traducida en una cadena de caracteres más limitada compatible con los nombres de red.

DNS
El DNS (Domain Name System)​ es un sistema de información que asocia nombres de dominio asignados en identificadores binarios asociados con los equipos conectados a la red,
esto para localizar y direccionarlos mundialmente. DNS está restringido en la práctica al uso de caracteres ASCII(Caracteres basados en el alfabeto latino).

IDN
El IDN (Internationalized Domain Name) es un nombre de dominio de Internet que (potencialmente) contiene caracteres no ASCII.
Como el estándar para nombres de dominio no permite tales caracteres, se a intentado encontrar una solucion, cambiando el estándar o 
acordando una manera de convertirlos nombres de dominio en ASCII estándar (Mediante IDNA) para mantener la estabilidad del DNS.

IDNA
El IDNA (Internationalizing Domain Names in Applications) es específicamente una técnica para crear nombres de dominio que consiste solamente
en etiquetas en las que el algoritmo ToASCII puede ser exitosamente aplicado, basado en la codificación ASCII Punycode de cadenas Unicode normalizadas.

ToASCII
La conversión entre las formas ASCII y no-ASCII de un nombre de dominio se realiza con el llamado ToASCII, deja sin ningún cambio cualquier etiqueta ASCII,
pero actuará si la etiqueta no es utilizable para DNS, de manera que si una etiqueta contiene al menos un carácter no ASCII, aplicará el algoritmo Nameprep
(Convierte la etiqueta a minúsculas y realiza otra normalización) y entonces se traducirá el resultado a ASCII usando Punycode y le antepone la cadena de cuatro caracteres "xn--".

Prefijo ACE
"xn--" se llama el prefijo ACE(ASCII Compatible Encoding) empleado para distinguir las etiquetas codificadas en Punycode de las etiquetas ASCII ordinarias.

Por medio de la "IDNA" (Utilizando el algoritmo "ToASCII", que va realizar la normalizacion mediante "Punycode") podemos obtener un nombre de dominio que posee el "prefijo ACE"
con el cual "DNS" apruebe la URL "http://中文.tw/" donde su nueva forma seria:

    http://xn--fiq228c.tw/

De esta manera DNS podra obtener la IP del sitio web para su acceso.

Lo mismo en el caso de https://💩.la/ que queda:

    https://xn--ls8h.la/

Fuentes:
(https://en.wikipedia.org/wiki/Character_encoding)
(https://es.wikipedia.org/wiki/Unicode)
(https://es.wikipedia.org/wiki/Sistema_de_nombres_de_dominio)
(https://es.wikipedia.org/wiki/Nombre_de_dominio_internacionalizado)
(https://es.wikipedia.org/wiki/Punycode)
(http://中文.tw/)
(https://xn--ls8h.la/)
(https://www.punycoder.com/)




