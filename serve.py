#!/usr/bin/env python3
import http.server, socketserver, os, sys
os.chdir(os.path.dirname(os.path.abspath(__file__)))
class H(http.server.SimpleHTTPRequestHandler):
    extensions_map = {**http.server.SimpleHTTPRequestHandler.extensions_map, '.wasm': 'application/wasm', '.js': 'text/javascript'}
port = int(sys.argv[1]) if len(sys.argv) > 1 else 8000
with socketserver.TCPServer(('', port), H) as s:
    print(f'http://localhost:{port}'); s.serve_forever()
