# Raspberry Pi 5 — Acesso remoto via SSH

## 1. Visão geral

Este documento registra a configuração de acesso remoto à **Raspberry Pi 5**, executando **Ubuntu 24.04 LTS**, sem necessidade de monitor e teclado após a inicialização (*headless*).

A Raspberry Pi utiliza uma conexão Wi-Fi previamente configurada e disponibiliza o terminal remotamente por **SSH**. O nome `rasp5.local` é resolvido na rede local por **mDNS**, anunciado pelo serviço **Avahi**.

### Dados da conexão

| Parâmetro | Valor |
|---|---|
| Equipamento | Raspberry Pi 5 |
| Sistema operacional | Ubuntu 24.04 LTS |
| Usuário | `teseu` |
| Hostname | `rasp5` |
| Endereço mDNS | `rasp5.local` |
| Protocolo de acesso | SSH (porta TCP 22, por padrão) |
| Interface sem fio | `wlan0` (verificar com `nmcli device status`) |

**Comando de acesso:**

```bash
ssh teseu@rasp5.local
```

## 2. Conexão automática à rede Wi-Fi

O **roteador convencional** e o **hotspot do celular** são configurados com **o mesmo SSID e a mesma senha**. Assim, a Raspberry Pi utiliza o mesmo perfil Wi-Fi salvo para conectar-se automaticamente à rede disponível, desde que os parâmetros de segurança sejam compatíveis.

Não é necessário cadastrar dois perfis apenas por serem dois pontos de acesso diferentes. O endereço IP da Raspberry Pi **pode mudar** de acordo com a rede; por isso, prefere-se o acesso por `rasp5.local`.

> **Importante:** a troca entre roteador e hotspot não é necessariamente instantânea enquanto uma conexão existente permanecer ativa. Além disso, o computador cliente precisa ter conectividade com a Raspberry Pi para usar o SSH; o endereço `.local` normalmente funciona apenas na mesma rede local, com mDNS permitido.

### Consultar o estado da rede

Na Raspberry Pi:

```bash
nmcli device status
nmcli connection show
hostname -I
```

### Confirmar a reconexão automática

Identifique o **nome do perfil** em `nmcli connection show` e execute:

```bash
sudo nmcli connection modify "NOME_DO_PERFIL" connection.autoconnect yes
```

Caso seja necessário cadastrar novamente a rede (substitua pelos dados reais):

```bash
sudo nmcli device wifi connect "NOME_DA_REDE" password "SENHA_DA_REDE" ifname wlan0
```

**Não registre a senha real neste README**, especialmente se o arquivo for publicado em um repositório.

## 3. Serviços necessários

### SSH

O **OpenSSH Server** deve estar instalado, ativo e habilitado para iniciar automaticamente:

```bash
sudo apt update
sudo apt install openssh-server
sudo systemctl enable --now ssh
systemctl status ssh
systemctl is-enabled ssh
```

O estado esperado é `active (running)` e `enabled`, respectivamente.

### Identificação pela rede (Avahi / mDNS)

O hostname configurado é `rasp5`. O **Avahi** permite anunciar o endereço `rasp5.local`:

```bash
hostnamectl
sudo apt install avahi-daemon
sudo systemctl enable --now avahi-daemon
systemctl status avahi-daemon
```

Para definir o nome em uma instalação nova:

```bash
sudo hostnamectl set-hostname rasp5
sudo systemctl restart avahi-daemon
```

Para testar a resolução na própria Raspberry Pi:

```bash
avahi-resolve-host-name rasp5.local
```

## 4. Procedimento normal de utilização

1. Ative o **roteador** ou o **hotspot do celular** com o SSID e a senha já cadastrados na Raspberry Pi.
2. Ligue a Raspberry Pi 5 e aguarde a inicialização do Ubuntu e a conexão ao Wi-Fi.
3. Conecte o computador à **mesma rede local**, ou garanta que ele possa alcançar a Raspberry Pi pela rede.
4. No terminal do computador, execute:

   ```bash
   ssh teseu@rasp5.local
   ```

5. Autentique-se conforme o método SSH configurado (senha da conta ou chave SSH).
6. Para encerrar a sessão SSH, execute `exit`.
7. Para desligar a Raspberry Pi com segurança, execute na sessão remota:

   ```bash
   sudo poweroff
   ```

O equipamento pode ser utilizado **sem monitor e teclado**, desde que o Ubuntu inicialize, conecte-se ao Wi-Fi e mantenha o SSH ativo.

## 5. Verificações e solução de problemas

### `Could not resolve hostname rasp5.local`

O computador não conseguiu traduzir o nome mDNS para um endereço IP. Verifique:

- Se Raspberry Pi e computador estão na mesma rede e podem se comunicar.
- Se o Avahi está ativo: `systemctl status avahi-daemon`.
- Se o hostname continua sendo `rasp5`: `hostnamectl`.
- Se a resolução funciona na Raspberry Pi: `avahi-resolve-host-name rasp5.local`.
- Se o computador cliente tem suporte a mDNS. No Ubuntu, por exemplo, pode ser necessário instalar `libnss-mdns`.
- Se a rede/hotspot bloqueia multicast ou isola dispositivos conectados.

No Ubuntu cliente, pode-se testar:

```bash
getent hosts rasp5.local
```

Caso o Avahi tenha sido reiniciado ou o hostname alterado, consulte:

```bash
sudo journalctl -u avahi-daemon -b --no-pager | tail -30
```

### SSH funciona pelo IP, mas não pelo nome

Isso geralmente indica um problema na **resolução mDNS**, não no servidor SSH. Na Raspberry Pi, descubra o IP:

```bash
hostname -I
```

No computador, tente (substituindo pelo endereço real):

```bash
ssh teseu@IP_DA_RASPBERRY
```

### `Connection refused` ou `Connection timed out`

Confira o serviço e a conectividade:

```bash
sudo systemctl status ssh
nmcli device status
sudo ufw status
```

Se o UFW estiver **ativo** e bloqueando a porta SSH, permita o serviço:

```bash
sudo ufw allow OpenSSH
```

Se o UFW estiver ativo e bloqueando mDNS, verifique a regra pertinente à porta UDP 5353. Evite modificar o firewall indiscriminadamente.

## 6. Observações

- O nome `rasp5.local` **não é um endereço público de Internet**: é uma identificação para descoberta na rede local por mDNS.
- O roteador e o hotspot do celular, embora usem o mesmo SSID e senha, podem fornecer **faixas de IP diferentes**.
- Para funcionar, a configuração de segurança e a banda/canal Wi-Fi do ponto de acesso devem ser compatíveis com a Raspberry Pi.
- Se no futuro for necessário acessar a Raspberry Pi **a partir de outra rede**, será preciso uma solução adicional (por exemplo, uma VPN), pois o mDNS não oferece acesso remoto pela Internet.

---

**Configuração operacional registrada:** `ssh teseu@rasp5.local` com reconexão automática à rede Wi-Fi conhecida, independentemente de seu ponto de acesso ser o roteador ou o celular, quando compatíveis.