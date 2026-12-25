# Enable Viacam (eViacam) — Fork Personalizado

Fork do [Enable Viacam (eViacam)](http://viacam.org) focado em **produtividade e acessibilidade prática no Windows**, com barra de cliques compacta na lateral esquerda, **rolagem do scroll**, **clique e segurar com o botão direito**, **macros de teclado nativas** (substituindo o AutoHotkey) e **configurações de câmera habilitadas no Windows**.

[![Build eViacam](https://github.com/ivomjunior/eviacam-fork/actions/workflows/build.yml/badge.svg)](https://github.com/ivomjunior/eviacam-fork/actions/workflows/build.yml)
[![Última Release](https://img.shields.io/github/v/release/ivomjunior/eviacam-fork?label=Download%20Windows%20x64)](https://github.com/ivomjunior/eviacam-fork/releases/latest)

> **Download rápido:** acesse a página de [**Releases**](https://github.com/ivomjunior/eviacam-fork/releases/latest) para baixar tanto o **Instalador (`.exe`)** quanto a **Versão Portátil (`.zip`)** para Windows 64-bit.

<p align="center">
  <img src="doc/images/click-bar-overview.svg" alt="Visão geral da Barra de Cliques lateral compacta e extensão de macros" width="680"/>
</p>

---

## 1. Como Instalar

### Windows (64-bit) — Opção 1: Instalador `.exe` (Recomendado)

1. Baixe **`eviacam-2.1.4-macro-setup-x64.exe`** na página de [Releases](https://github.com/ivomjunior/eviacam-fork/releases/latest).
2. Execute o instalador (disponível em **Português (Brasil)** e **Inglês**).
3. Escolha se deseja criar atalho na Área de Trabalho e/ou **Iniciar Enable Viacam com o Windows**.
4. Ao concluir, o programa já pode ser aberto pelo Menu Iniciar.

> **Aviso do Windows SmartScreen:** como este é um projeto open-source sem certificado pago de assinatura de código, o Windows pode exibir a tela *"O Windows protegeu o seu computador"*. Clique em **Mais informações → Executar assim mesmo**.

### Windows (64-bit) — Opção 2: Versão Portátil `.zip`

1. Baixe **`eviacam-2.1.4-macro-portable-x64.zip`** na página de [Releases](https://github.com/ivomjunior/eviacam-fork/releases/latest).
2. Extraia a pasta em qualquer local (ex.: `C:\eViacam\`).
3. Abra **`eviacam.exe`**.

A versão portátil já inclui todas as DLLs necessárias (`OpenCV 4.6.0`, `wxWidgets 3.2.6`, `MSVC x64 CRT`), recursos, traduções (`pt_BR`) e arquivos de ajuda — não precisa instalar nada previamente na máquina.

### Migrar suas configurações e macros para outro PC

As configurações, perfis e macros ficam salvas no Registro do Windows, em:

```text
HKEY_CURRENT_USER\Software\eviacam
```

- Na máquina de origem: abra o `regedit`, clique com o botão direito em `eviacam` → **Exportar** (salve um arquivo `.reg`).
- Na nova máquina: dê dois cliques no `.reg` antes de abrir o eViacam.

### Substituir uma instalação oficial anterior em `Program Files (x86)`

Se você já tem o eViacam oficial instalado em `C:\Program Files (x86)\Enable Viacam\bin` (por exemplo, por causa de uma tarefa agendada):

1. Feche o eViacam.
2. Renomeie `bin` para `bin-original` (backup).
3. Copie **todo o conteúdo** da versão portátil para uma nova pasta `bin` (não copie apenas o `.exe`, pois as DLLs de OpenCV e wxWidgets mudaram).
4. Execute `C:\Program Files (x86)\Enable Viacam\bin\eviacam.exe`.

### Linux (compilar a partir do código-fonte)

```bash
sudo apt-get update
sudo apt-get install -y --no-install-recommends \
  build-essential autoconf automake libtool autopoint gettext pkg-config \
  libwxgtk3.2-dev libopencv-dev libgtk-3-dev libxtst-dev libxext-dev libv4l-dev

chmod +x autogen.sh
./autogen.sh
./configure
make -j$(nproc)
```

---

## 2. Como Utilizar

### Barra de Cliques lateral compacta

Por padrão, a barra abre ancorada no **canto superior esquerdo**, apenas com a altura/largura necessária para os ícones (sem cobrir o botão Iniciar do Windows):

- **Pausar / Reativar cliques:** pausa a geração automática de cliques e solta automaticamente qualquer macro ativa.
- **Esquerdo / Meio / Direito:** tipos padrão de clique.
- **Clicar e segurar (Esquerdo / Direito):** pressione uma vez para segurar o botão e outra para soltar.
- **Duplo clique:** envia dois cliques esquerdos.
- **Rolar para cima / Rolar para baixo:** executa rolagem vertical do scroll do mouse.
- **Mostrar / Ocultar janela principal:** alterna a janela da câmera.
- **Expandir / Recolher macros (`▼` / `▲`):** abre ou fecha a extensão inline de macros como continuação da própria barra.

### Localização da barra e quantidade de rolagem

Em **Configuração → Clique → Janela de clique**:
- **Localização:** escolha entre flutuante (horizontal/vertical) ou ancorada no topo, base, esquerda ou direita.
- **Quantidade de rolagem:** define quantos passos cada clique em *Rolar para cima* / *Rolar para baixo* envia (de `1` a `20`, padrão `3`).

### Macros de Teclado Nativas

<p align="center">
  <img src="doc/images/macros-config-overview.svg" alt="Aba Configuração → Macros" width="700"/>
</p>

Abra **Configuração → Opções de perfil → Macros** para gerenciar a lista de botões de macro. Cada linha corresponde diretamente a um botão na extensão inline da barra de cliques.

**Macros pré-configuradas (padrão inicial):**

| Tecla | Símbolo na barra | Modo padrão | Intervalo |
|---|---|---|---|
| Shift | `⇧` | Segurar (ON/OFF) | — |
| Ctrl | `CTRL` | Segurar (ON/OFF) | — |
| Alt | `ALT` | Segurar (ON/OFF) | — |
| Espaço | `_` | Repetir (ON/OFF) | `50 ms` |
| F | `F` | Repetir (ON/OFF) | `50 ms` |
| Tab | `⇥` | Repetir (ON/OFF) | `50 ms` |

**Modos de função disponíveis:**
1. **Apertar e soltar:** envia um toque único na tecla (ou combinação).
2. **Segurar (ON/OFF):** pressiona no primeiro clique (botão fica **verde**) e solta no segundo.
3. **Repetir (ON/OFF):** repete continuamente no intervalo configurado (`10` a `5000 ms`) até clicar novamente.
4. **Repetir N vezes:** envia a tecla/combinação `N` vezes (`1` a `999`) com intervalo fixo de **`50 ms`** e desativa automaticamente ao terminar (também é possível interromper clicando de novo). Em macros de 1 tecla, exibe um selo discreto como `5x`.

**Combinações de 1, 2 ou 3 teclas:**
- Use o seletor no início de cada linha (**`1 tecla`**, **`2 teclas`** ou **`3 teclas`**).
- Escolha cada tecla pelo dropdown ou pelo botão de captura **`...`**.
- Modificadores são pressionados em ordem e soltos na ordem inversa.
- Na barra de cliques, combinações aparecem de forma compacta em linhas (ex.: `CTRL+` / `SHF+` / `ESC`).

**Foco e `Alt+Tab` opcional:**
- A barra foi configurada no Windows com `WS_EX_NOACTIVATE` + `WM_MOUSEACTIVATE → MA_NOACTIVATE`, evitando roubar o foco da janela em uso ao clicar nos botões de macro.
- Caso algum jogo ou aplicativo específico exija troca explícita de janela, marque a opção **`Alt+Tab`** na linha da macro.

> **Nota sobre `Ctrl+Alt+Del`:** o Windows bloqueia a simulação de `Ctrl+Alt+Del` no nível do kernel por segurança (mesmo via `SendInput`). Outras combinações de 2 ou 3 teclas (como `Ctrl+Shift+Esc` para o Gerenciador de Tarefas, `Ctrl+C`, `Alt+F4`, etc.) funcionam normalmente.

### Configurações da Câmera (Windows)

Acesse **Configuração → Opções gerais → Câmera → Configurações...** para abrir o diálogo nativo do driver DirectShow (brilho, contraste, exposição manual, ganho, balanço de branco, foco, zoom, etc., conforme suportado pela sua webcam), mesmo enquanto a captura do OpenCV continua rodando.

---

## 3. Alterações Detalhadas deste Fork

Cada modificação abaixo foi criada para resolver uma necessidade real de uso diário:

1. **Barra de cliques na lateral esquerda e seletor de localização no Windows**
   - Alterou o ancoramento padrão para a lateral esquerda (`LEFT_DOCKED`) e habilitou o seletor `Localização:` nas configurações do Windows (antes limitado ao Linux).
   - Principais arquivos: `src/clickwindowcontroller.cpp`, `wxutil/wxappbar.h`, `wxutil/wxappbar.cpp`, `src/wconfiguration.cpp`.

2. **Correção de escala e nitidez em High DPI (`PerMonitorV2`)**
   - Adicionou manifesto Windows `PerMonitorV2` no link do executável para eliminar ícones borrados e fora de escala em monitores com zoom (125%, 150%, etc.).
   - Principal arquivo: `.github/workflows/build.yml` (`build_win/eviacam.manifest`).

3. **Barra compacta (sem obstruir o menu Iniciar)**
   - Redimensionou a área ancorada (`wxAppBar`) para ocupar apenas o tamanho necessário aos ícones em vez de toda a lateral da tela.
   - Principais arquivos: `wxutil/wxappbar.cpp`, `src/clickwindow.cpp`.

4. **Remoção do logo superior e ancoragem no topo / canto superior esquerdo**
   - Removeu o ícone decorativo superior sem função (`eviacam_gray_bg.xpm`) dos layouts de bitmap e ancorou a barra ao topo (`workArea.top`) nas laterais e ao canto superior esquerdo (`workArea.left, workArea.top`) quando no topo.
   - Principais arquivos: `src/resources/clickWindowBitmap.xrc`, `src/resources/clickWindowBitmapVertical.xrc`, `wxutil/wxappbar.cpp`.

5. **Botão de clicar e segurar com o botão direito (`DRAG_RIGHT`)**
   - Adicionou a ação de arrastar/segurar com o botão direito do mouse com conjunto completo de ícones `48×48` XPM espelhados nos estados normal, selecionado, travado e desativado.
   - Principais arquivos: `src/clickwindowcontroller.*`, `src/clickwindow.*`, `src/clickwindowbitmap.*`, `src/clickwindowtext.*`, `src/resources/buttonDragRight*.xpm`.

6. **Botões de rolagem (Scroll Up / Scroll Down) e quantidade configurável**
   - Adicionou dois novos botões na barra para rolar para cima e para baixo, além do controle **Quantidade de rolagem** (`1–20`, padrão `3`) na aba **Configuração → Clique → Janela de clique**.
   - Principais arquivos: `wxutil/mousecontrol.*`, `src/mousecommand.h`, `src/pointeraction.*`, `src/clickwindow*`, `src/wconfiguration.*`, `src/resources/buttonScroll*.xpm`.

7. **Sistema nativo de macros de teclado (sem AutoHotkey)**
   - Substituiu o script externo em AutoHotkey v2 por um gerenciador nativo em C++ (`CMacroManager`) integrado diretamente ao eViacam.
   - Inclui janela não-ativadora (`WS_EX_NOACTIVATE`), botão de expandir/recolher inline na barra, renderizador vetorial `48×48` (`macroicon.cpp`) com destaque verde (`#24A84B`) quando ativo, símbolos de tecla (`⇧`, `⇥`, `_`, `CTRL`, `ALT`, etc.), aba **Macros** em lista dinâmica com captura de tecla e `Alt+Tab` opcional.
   - Principais arquivos: `src/macromanager.*`, `src/macroicon.*`, `src/keyboardcode.*`, `src/wgetkey.*`, `src/clickwindow*`, `src/wconfiguration.*`, `wxutil/wxappbar.*`.

8. **Modo *Repetir N vezes (50 ms)* e combinações de 1, 2 ou 3 teclas**
   - Adicionou o modo `MACRO_BURST` com contagem configurável (`1–999`) em intervalo fixo de `50 ms` e atualização automática do estado visual via `IMacroStateListener`.
   - Expandiu cada macro para suportar `1`, `2` ou `3` teclas combinadas com pressionamento em ordem e liberação na ordem inversa, persistência retrocompatível no Registro e exibição compacta em múltiplas linhas no botão.
   - Principais arquivos: `src/macromanager.*`, `src/macroicon.*`, `src/clickwindowcontroller.*`, `src/clickwindowbitmap.cpp`, `src/clickwindowtext.cpp`, `src/wconfiguration.*`.

9. **Configurações da câmera reativadas no Windows (DirectShow)**
   - Implementou `HasSettingsDialog()` e `ShowSettingsDialog()` diretamente em `CCameraCV` usando DirectShow (`ISpecifyPropertyPages` + `OleCreatePropertyFrame`), liberando o botão **Configurações...** em **Opções gerais → Câmera** sem alterar a captura do OpenCV.
   - Principais arquivos: `creavision/crvcamera_cv.h`, `creavision/crvcamera_cv.cpp`.

10. **CI/CD automatizado, tradução `pt_BR`, portátil e instalador**
    - Workflow GitHub Actions compilando Windows x64 (`MSVC + wxWidgets 3.2.6 + OpenCV 4.6.0`) e Linux (`GCC + wxGTK 3.2 + OpenCV 4`).
    - Traduções em Português (`po/pt_BR.po`) atualizadas para todos os novos controles.
    - Empacotamento automático do `.zip` portátil (com runtime MSVC x64 incluso) e do instalador Inno Setup 6 (`win32/installer-x64.iss`).

---

## 4. Branches e Versões

| Referência | Descrição |
|---|---|
| `main` | Versão atual completa (barra lateral, DPI, scroll, arrastar direito, macros nativas, câmera DirectShow). |
| `macro` | Branch de desenvolvimento das macros e melhorias atuais (sincronizada com `main`). |
| Tag `v2.1.4-custom-v1` | Ponto de restauração congelado com apenas a barra lateral esquerda compacta, DPI corrigido e ancoragem no topo. |
| Tag `v2.1.4-macro` | Release completa com instalador `.exe` e pacote portátil `.zip` para Windows x64. |

---

## 5. Créditos e Licença

Este fork é distribuído sob a licença **GNU General Public License v3 (GPLv3)** — consulte o arquivo [`COPYING`](COPYING) para detalhes.

Projeto original **Enable Viacam (eViacam)** por **Cesar Mauri Loba** (CREA Software Systems) — veja [`AUTHORS`](AUTHORS), [`THANKS`](THANKS) e o [`README`](README) original.
