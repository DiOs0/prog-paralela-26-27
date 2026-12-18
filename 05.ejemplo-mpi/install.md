# Instalar MPI

## Actualizar Ubuntu
```bash
sudo apt update
sudo apt upgrade
```

## Instalar MPI
```bash
sudo apt update
sudo apt install libopenmpi-dev
```

## Verificar la instalacion
```bash
mpiexec --version
mpicc --version
mpiexec -n 4 hostname
```

## Correr el programa

```bash
mpiexec -n 4 ./ejemplo-mpi
```
