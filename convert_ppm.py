from PIL import Image
import sys
import os

"""
convert_ppm.py

Melhoria: se nenhum argumento for passado, o script tenta abrir um diálogo de seleção
com Tkinter (se disponível). Se Tkinter não existir ou não puder abrir, ele lista
arquivos .ppm no diretório atual e pede para o usuário escolher por número.

Uso:
  python convert_ppm.py <arquivo.ppm>
  python convert_ppm.py <diretorio>   # lista .ppm dentro do diretório
  python convert_ppm.py               # interativo (file dialog ou lista)
"""

def choose_file_interactive(start_dir=os.getcwd()):
    # Tenta usar Tkinter para um diálogo gráfico de seleção de arquivo
    try:
        import tkinter as tk
        from tkinter import filedialog
        root = tk.Tk()
        root.withdraw()
        fp = filedialog.askopenfilename(initialdir=start_dir, title='Selecione um arquivo PPM', filetypes=[('PPM files','*.ppm'),('All files','*.*')])
        root.destroy()
        if fp:
            return fp
    except Exception:
        pass

    # Fallback: listar arquivos .ppm e pedir seleção por número
    files = [f for f in os.listdir(start_dir) if f.lower().endswith('.ppm')]
    if not files:
        print('Nenhum arquivo .ppm encontrado em', start_dir)
        return None
    print('Arquivos PPM encontrados:')
    for i,f in enumerate(files):
        print(f'{i+1}: {f}')
    try:
        sel = input('Escolha o número do arquivo (enter para 1): ').strip()
        idx = int(sel)-1 if sel else 0
        if idx < 0 or idx >= len(files):
            print('Seleção inválida')
            return None
        return os.path.join(start_dir, files[idx])
    except Exception as e:
        print('Entrada inválida:', e)
        return None


def read_ppm(path):
    with open(path, 'rb') as f:
        header = f.readline()
        if header.strip() != b'P6':
            raise RuntimeError('Formato PPM não suportado: esperado P6')

        def read_token():
            while True:
                line = f.readline()
                if not line:
                    raise RuntimeError('EOF inesperado')
                line = line.strip()
                if line.startswith(b'#') or len(line) == 0:
                    continue
                return line

        dims = read_token().split()
        if len(dims) < 2:
            raise RuntimeError('Cabeçalho inválido (dimensões)')
        width = int(dims[0]); height = int(dims[1])
        maxv = int(read_token())
        expected = width * height * 3
        data = f.read(expected)
        if len(data) != expected:
            raise RuntimeError(f'Dados insuficientes: esperado {expected} bytes, obtido {len(data)}')
    return width, height, data


def convert_and_save(ppm_path):
    width, height, data = read_ppm(ppm_path)
    img = Image.frombytes('RGB', (width, height), data)
    base = os.path.splitext(os.path.basename(ppm_path))[0]
    out_dir = os.path.dirname(ppm_path) or os.getcwd()
    out_path = os.path.join(out_dir, base + '.png')
    img.save(out_path)
    print('Saved', out_path)
    return out_path


def main():
    arg = sys.argv[1] if len(sys.argv) > 1 else None
    path = None
    if arg:
        # Se for diretório, listar arquivos .ppm dentro e pedir seleção
        if os.path.isdir(arg):
            path = choose_file_interactive(arg)
        else:
            path = arg
    else:
        path = choose_file_interactive(os.getcwd())

    if not path:
        print('Nenhum arquivo selecionado. Saindo.')
        sys.exit(1)

    try:
        out = convert_and_save(path)
        return 0
    except Exception as e:
        print('Error:', e)
        return 1


if __name__ == '__main__':
    sys.exit(main())
