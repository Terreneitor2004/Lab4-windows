# Lab004 
### Operating Systems con windows 

---

## ¿Qué es un Proceso?

Un **proceso** es un programa en ejecución. Cuando abres un `.exe`, Windows crea un proceso que tiene:
- Su propio espacio de memoria
- Un identificador único llamado **PID** (Process ID)
- Un estado (corriendo, esperando, terminado)

---
## Estructura del proyecto
```
Lab004/
│
├── task1.c          # Crear un proceso hijo
├── task2.c          # Sincronizar padre e hijo
├── task3.c          # Comunicación por Pipes
├── task4.c          # Múltiples procesos hijos
├── task5.c          # Memoria compartida
├── Makefile         # Compilar todo de una vez
│
└── bin/             # Carpeta donde se generan los .exe
    ├── task1.exe
    ├── task2.exe
    ├── task3.exe
    ├── task4.exe
    └── task5.exe
```

---

## Cómo compilar y ejecutar el programa 

### 1. Compilar todo
Abrir PowerShell en la carpeta del proyecto y ejecutar:
```powershell
mingw32-make
```
### 2. Ejecutar cada tarea
```powershell
.\task1.exe
```
### 3. Limpiar los ejecutables
```powershell
mingw32-make clean
```
---
## Task 1 — Crear un proceso hijo
**Archivo:** task1.c
### ¿Qué es lo que hace?
El programa se ejecuta, imprime su propio PID como **padre**, y luego crea una copia de sí mismo que actúa como **hijo**. El hijo imprime su PID y el PID de su padre.

### Función principal: `CreateProcess()`
En Windows no existe `fork()` como en Linux. En su lugar usamos `CreateProcess()`, que lanza un nuevo ejecutable desde cero. Para saber si el proceso es padre o hijo, le pasamos el argumento `"child"` por línea de comandos.

### Flujo del programa
```
task1.exe arranca
Imprime: "Parent Process: PID=XXXX"
Llama CreateProcess("task1.exe child XXXX")
Nuevo proceso arranca con arg "child"
Imprime: "Child Process: PID=YYYY, Parent PID=XXXX"
```

### Output esperado
```
Parent Process: PID=XXXXX
Child Process: PID=XXXXX, Parent PID=XXXXX
```

---

## Task 2 — Sincronizar padre e hijo
**Archivo:** task2.c

### ¿Qué hace?
El padre espera a que el hijo termine **antes** de continuar. Sin sincronización, el padre podría terminar antes que el hijo y dejar recursos sin liberar.

### Función principal: `WaitForSingleObject()`
Esta función **bloquea** al padre hasta que el proceso hijo termine. El handle (identificador) del proceso hijo se "señaliza" automáticamente cuando el hijo termina.

```
WaitForSingleObject(pi.hProcess, INFINITE);
```

### ¿Por qué es importante?
Sin WaitForSingleObject() el padre terminaría primero y el hijo quedaría como un proceso "huérfano". Siempre hay que esperar a los hijos para limpiar correctamente.

### Output esperado
```
Child Process: PID=XXXXX, Parent PID=XXXXX
Parent Process: Child has finished execution.
```

## Task 3 — Comunicación por Pipes

**Archivo:** task3.c

### ¿Qué hace?
El padre y el hijo se comunican a través de un **pipe**. El padre escribe un mensaje y el hijo lo lee. Es comunicación en **una sola dirección**.

### ¿Qué es un Pipe?
Un pipe es un canal de comunicación con dos extremos:
- **Extremo de escritura** → el padre escribe aquí
- **Extremo de lectura** → el hijo lee de aquí

Los datos viajan en orden FIFO (primero en entrar, primero en salir).

### Función principal: `CreatePipe()`
```
CreatePipe(&hRead, &hWrite, &sa, 0);
```

### Flujo del programa
```
Padre crea el pipe (hRead, hWrite)
Padre lanza al hijo pasándole hRead
Padre escribe "Hello from Parent" en hWrite
Padre cierra hWrite  ← esto señaliza fin de datos al hijo
Hijo lee de hRead → imprime el mensaje
```

### Output esperado
```
Parent Process: Writing "Hello from Parent"
Child Process: Received "Hello from Parent"
```

---

## Task 4 — Múltiples procesos hijos

**Archivo:** task4.c

### ¿Qué hace?
El padre crea **3 hijos** en un loop y espera a que todos terminen antes de continuar.

### Función principal: `WaitForMultipleObjects()`
A diferencia de `WaitForSingleObject()` que espera uno solo, esta función espera a **todos** los hijos a la vez:
```
WaitForMultipleObjects(3, handles, TRUE, INFINITE);
```

### Flujo del programa
```
Padre imprime su PID
Loop i=1,2,3:
CreateProcess → crea hijo i
Padre llama WaitForMultipleObjects (espera a los 3)
Hijo 1 imprime su PID
Hijo 2 imprime su PID
Hijo 3 imprime su PID
```

### Output esperado
```
Parent Process: PID=XXXXX
Child 1: PID=XXXXX, Parent PID=XXXXX
Child 2: PID=XXXXX, Parent PID=XXXXX
Child 3: PID=XXXXX, Parent PID=XXXXX
```

---

## Task 5 — Memoria Compartida (Avanzado)

**Archivo:** task5.c

### ¿Qué hace?
El padre y el hijo comparten la **misma región de memoria**. El padre escribe datos ahí y el hijo los lee directamente, sin copiar nada por el kernel. Es el método de IPC más rápido.

### ¿Cómo funciona la memoria compartida?
Normalmente cada proceso tiene su propia memoria y no puede ver la del otro. La memoria compartida es una excepción: el sistema operativo mapea las **mismas páginas físicas** en el espacio de ambos procesos.

### ¿Por qué el Event?
Sin el Event, el hijo podría intentar leer **antes** de que el padre termine de escribir (condición de carrera). El Event garantiza el orden correcto:
```
Padre escribe datos
Padre llama SetEvent() = "datos listos"
Hijo llama WaitForSingleObject(hEvent), espera la señal
Hijo lee los datos y ahora sí es seguro
```
### Output esperado
```
Parent Process: Writing "Shared Memory Example"
Child Process: Read "Shared Memory Example"
```
