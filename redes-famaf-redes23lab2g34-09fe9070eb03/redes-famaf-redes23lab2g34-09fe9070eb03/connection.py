# encoding: utf-8
# Revisión 2019 (a Python 3 y base64): Pablo Ventura
# Copyright 2014 Carlos Bederián
# $Id: connection.py 455 2011-05-01 00:32:09Z carlos $

import os
import socket
from constants import *
from base64 import b64encode


class Connection(object):
    """
    Conexión punto a punto entre el servidor y un cliente.
    Se encarga de satisfacer los pedidos del cliente hasta
    que termina la conexión.
    """

    def __init__(self, socket: socket.socket, directory: str, address: str):
        """
        Inicializacion de connection
        """
        self.socket = socket
        self.directory = directory
        self.address = address
        self.connected = False
        self.buffer = ''

    def handle(self):
        """
        Atiende eventos de la conexión hasta que termina.
        """
        print(f"[NEW CONNECTION] {self.address} connected")
        self.connected = True
        while self.connected:
            request = self.read_line()
            if not '\n' in request:
                try:
                    self.interp_request(request)
                except Exception as e:
                    print(f"INTERNAL ERROR: {e}")
                    res = f"{INTERNAL_ERROR} {error_messages[INTERNAL_ERROR]}"
                    self._send(res)
                    self.quit()
            else:
                res = f"{BAD_EOL} {error_messages[BAD_EOL]}"
                self._send(res)
                self.quit()

        self.socket.close()

    def get_file_listing(self):
        """
        Este comando busca obtener la lista de archivos que estan actualmente disponibles para ser pedidos
        """
        res = f"{CODE_OK} {error_messages[CODE_OK]}" + EOL

        for file in os.listdir(self.directory):
            res = res + f"{file} {EOL}"

        self._send(res)

    def get_metadata(self, filename: str):
        """
        Este comando recibe un filename y si existe

        entonces el servidor envia un mensaje indicando su tamano en bytes
        """

        no_error = True
        if not os.path.isfile(os.path.join(self.directory, filename)):
            no_error = False
            res = f"{FILE_NOT_FOUND} {error_messages[FILE_NOT_FOUND]}"
            self._send(res)
        if (not no_error) and not set(filename).issubset(VALID_CHARS):
            no_error = False
            res = f"{INVALID_ARGUMENTS} {error_messages[INVALID_ARGUMENTS]}"
            self._send(res)

        if no_error:
            res = f"{CODE_OK} {error_messages[CODE_OK]}" + EOL
            metadata = os.path.getsize(os.path.join(self.directory, filename))
            res = res + f"{str(metadata)}"
            self._send(res)

    def get_slice(self, filename: str, offset: int, size: int):
        """"
          Recibe un FILENAME como argumento y pretende obtener un slice o parte

          Offset indica el byte de inicio y size indica el tamano de la slice

          La slice enviada esta codificada en base64
        """
        no_error = True

        if not os.path.isfile(os.path.join(self.directory, filename)):
            no_error = False
            res = f"{FILE_NOT_FOUND} {error_messages[FILE_NOT_FOUND]}"
            self._send(res)

        if (not no_error) and not set(filename).issubset(VALID_CHARS):
            no_error = False
            res = f"{INVALID_ARGUMENTS} {error_messages[INVALID_ARGUMENTS]}"
            self._send(res)

        file_size = os.path.getsize(os.path.join(self.directory, filename))
        if (not no_error) or file_size < offset + size or offset < 0:
            no_error = False
            res = f"{BAD_OFFSET} {error_messages[BAD_OFFSET]}"
            self._send(res)

        if no_error:
            res = f"{CODE_OK} {error_messages[CODE_OK]}"
            self._send(res)
            path = os.path.join(self.directory, filename)
            file = open(path, 'rb')
            file.seek(offset)
            aux = size
            while aux > 0:
                file_slice = file.read(aux)
                aux = aux - len(file_slice)
                self._send(file_slice, encoding='b64encode')
            file.close()
            res = ''
            self._send(res)  # To add EOL to the encoded message

    def quit(self):
        """
            Busca terminar la conexion
        """
        res = f"{CODE_OK} {error_messages[CODE_OK]}"
        self._send(res)
        self.connected = False
        print("End connection")

    def _send(self, message: str, encoding="ascii"):
        """
        Envía el mensaje 'message' al server, seguido por el terminador de
        línea del protocolo. (EOL)

        Si se da un timeout, puede abortar con una excepción socket.timeout.

        También puede fallar con otras excepciones de socket.
        """
        if encoding == "ascii":
            message = message + EOL
            message = message.encode("ascii")

        if encoding == "b64encode":
            message = b64encode(message)

        while message:
            bytes_sent = self.socket.send(message)
            assert bytes_sent > 0
            message = message[bytes_sent:]

    def _recv(self):
        """
        Recibe datos y acumula en el buffer interno.

        Para uso privado del servidor.
        """
        data = self.socket.recv(4096).decode("ascii")
        self.buffer += data

        if len(data) == 0:
            res = f"{BAD_REQUEST} {error_messages[BAD_REQUEST]}"
            self._send(res)
            self.quit()

    def read_line(self):
        """
        Espera datos hasta obtener una línea completa delimitada por el
        terminador del protocolo.

        Devuelve la línea, eliminando el terminaodr y los espacios en blanco
        al principio y al final.
        """
        while not EOL in self.buffer and self.connected:
            self._recv()

        if EOL in self.buffer:
            response, self.buffer = self.buffer.split(EOL, 1)
            return response.strip()
        else:
            self.quit()
            return ""

    # Si no casteas a str, no te deja usar split
    def interp_request(self, request: str):
        """
        Recibe lo que envio el usuario y interpreta lo que quiere para ejecutarlo.

        Si lo que quiere no es posible(Debido a un error en argumentos o debido a un error en el comando), retorna un error
        """
        print(f"{request}")
        interp = request.split()

        match interp:
            case['get_file_listing']:
                self.get_file_listing()
            case['get_metadata', str(arg1)]:
                self.get_metadata(arg1)
            case['get_slice', arg1, arg2, arg3] if arg2.isdigit() and arg3.isdigit():
                self.get_slice(str(arg1), int(arg2), int(arg3))
            case['quit']:
                self.quit()
            case['get_file_listing', *_]:
                res = f"{INVALID_ARGUMENTS} {error_messages[INVALID_ARGUMENTS]}"
                self._send(res)
            case['get_metadata', *_]:
                res = f"{INVALID_ARGUMENTS} {error_messages[INVALID_ARGUMENTS]}"
                self._send(res)
            case['get_slice', *_]:
                res = f"{INVALID_ARGUMENTS} {error_messages[INVALID_ARGUMENTS]}"
                self._send(res)
            case['quit', *_]:
                res = f"{INVALID_ARGUMENTS} {error_messages[INVALID_ARGUMENTS]}"
                self._send(res)
            case _:
                res = f"{INVALID_COMMAND} {error_messages[INVALID_COMMAND]}"
                self._send(res)
