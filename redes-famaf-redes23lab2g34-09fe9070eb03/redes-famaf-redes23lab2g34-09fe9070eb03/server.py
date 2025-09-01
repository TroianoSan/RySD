#!/usr/bin/env python
# encoding: utf-8
# Revisión 2019 (a Python 3 y base64): Pablo Ventura
# Revisión 2014 Carlos Bederián
# Revisión 2011 Nicolás Wolovick
# Copyright 2008-2010 Natalia Bidart y Daniel Moisset
# $Id: server.py 656 2013-03-18 23:49:11Z bc $
import sys  # agregado, si no no funciona sys.
import optparse
import socket
import connection
import os
import threading  # Idea sacada de https://www.techwithtim.net/tutorials/socket-programming/
from constants import *

MAX_THREAD = 8


class Server(object):
    """
    El servidor, que crea y atiende el socket en la dirección y puerto
    especificados donde se reciben nuevas conexiones de clientes.
    """

    def __init__(self, addr=DEFAULT_ADDR, port=DEFAULT_PORT,
                 directory=DEFAULT_DIR):
        if not os.path.isdir(directory):
            os.mkdir(directory)
            print(f"{directory} Ha sido creado en la inicializacion del server. El cliente no tendra archivos a menos que los ingrese en {directory} antes que entre")
        print("Serving %s on %s:%s." % (directory, addr, port))
        self.server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.server_socket.bind((addr, port))
        self.server_directory = directory
        self.max_thread = MAX_THREAD

    def serve(self):
        """
        Loop principal del servidor. Se acepta una conexión a la vez
        y se espera a que concluya antes de seguir.
        """
        self.server_socket.listen(self.max_thread)
        while True:
            if (threading.active_count()-1) < self.max_thread:
                conn, address = self.server_socket.accept()
                thread = threading.Thread(
                    target=self.handle_client, args=(conn, address))
                thread.start()
                print(f"[ACTIVE CONNECTIONS] {threading.active_count() - 1}")

    def handle_client(self, conn, address):
        connection_instance = connection.Connection(
            conn, self.server_directory, address)
        connection_instance.handle()


def main():
    """Parsea los argumentos y lanza el server"""

    parser = optparse.OptionParser()
    parser.add_option(
        "-p", "--port",
        help="Número de puerto TCP donde escuchar", default=DEFAULT_PORT)
    parser.add_option(
        "-a", "--address",
        help="Dirección donde escuchar", default=DEFAULT_ADDR)
    parser.add_option(
        "-d", "--datadir",
        help="Directorio compartido", default=DEFAULT_DIR)

    options, args = parser.parse_args()
    if len(args) > 0:
        parser.print_help()
        sys.exit(1)
    try:
        port = int(options.port)
    except ValueError:
        sys.stderr.write(
            "Numero de puerto invalido: %s\n" % repr(options.port))
        parser.print_help()
        sys.exit(1)

    server = Server(options.address, port, options.datadir)
    server.serve()


if __name__ == '__main__':
    main()
