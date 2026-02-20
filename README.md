Durante este laboratorio, se exploro cómo el SO Linux maneja la creación de nuevos procesos, cómo hace para que no se sobreescriban entre ellos y cómo logran enviarse mensajes. Todo esto se implemento utilizando el lenguaje C y las Syscalls nativas de Linux.
A continuación, se explica cómo funciona cada uno de estos mecanismos.

1. Los pasos para la creación de procesos
En Linux, crear un proceso no significa empezar un programa desde cero, sino clonar uno que ya se está ejecutando. Para eso se utilizo la función fork().
El proceso de creación funciona de la siguiente manera:
 - Llamada al sistema: El programa principal ejecuta fork().
 - Clonación: En ese milisegundo, el SO hace una copia exacta de toda la memoria, las variables y el estado del programa. Ahora tenemos dos procesos idénticos corriendo al mismo tiempo.
 - Bifurcación del código: Para saber qué código debe ejecutar cada uno, revisamos el valor que devuelve fork():
    Si devuelve 0, sabemos que estamos dentro del proceso Hijo.
    Si devuelve un número mayor a 0 estamos en el proceso Padre.
    Si devuelve -1, significa que hubo un error y el hijo no se creó.
Gracias a las funciones getpid() y getppid(), cada proceso puede saber su propia identidad y la de su creador, lo cual es vital para organizarlos.

2. Cómo funciona la sincronización
Al momento de crear un proceso hijo y no hacer nada más, ambos procesos corren a la vez. Esto es un problema porque el Padre podría terminar su ejecución antes que el Hijo, dejando al hijo "huérfano" o creando procesos que consumen recursos en Linux.
Para solucionar esto, se utilizo la sincronización mediante las funciones wait() y waitpid().
Funcionan cuando el proceso Padre llega a la línea donde está wait(), el SO lo deja en estado de suspensión.
El Padre se queda pausado esperando pasivamente hasta que el proceso Hijo termine su tarea y ejecute un exit() o un return.
Una vez que el Hijo muere, el Sistema Operativo despierta al Padre, quien ahora puede continuar y terminar su propio código.

3. Cómo funcionan los mecanismos IPC
Como el fork() crea procesos en espacios de memoria totalmente separados, si el Hijo cambia una variable, el Padre no se entera. Para que sepan que esta sucediendo, se implemento dos mecanismos de Comunicación Inter-Procesos:
A) Pipes:
Un Pipe funciona literalmente como un tubo de datos que conecta a dos procesos.
Al usar la función pipe(fd), el sistema da dos extremos: el fd[1] para escribir y el fd[0] para leer.
Para comunicarlos, el Padre escribe un mensaje de texto en el extremo de escritura y el Hijo se queda esperando en el otro extremo para leerlo y mostrarlo en pantalla.
B) Memoria Compartida:
Este es un mecanismo que en lugar de enviarse mensajes por pipes, se le pide al SO que cree una espacion en la memoria RAM a la que ambos procesos tuvieran acceso al mismo tiempo.
se uso la funcion shmget() para reservar un bloque de memoria de 1024 bytes.
Luego se uso shmat() para conectar esa memoria a las variables del programa en C.
Así, el Padre simplemente escribe una cadena de texto en esa memoria, y el Hijo puede leerla instantáneamente como si fuera una variable normal. Al terminar, es crucial desconectar y destruir esa memoria para no dejar basura en la RAM.

4. Screenshots de las tareas
   - tarea 1
     <img width="934" height="71" alt="Lab004 (Task1)" src="https://github.com/user-attachments/assets/ddf6fa75-08a8-4616-b80e-1df18f4316cc" />

   - tarea 2
     <img width="891" height="76" alt="Lab004 (Task2)" src="https://github.com/user-attachments/assets/6f2607bd-0500-4e0c-ac9a-f8dd42935119" />

   - tarea 3
     <img width="903" height="89" alt="Lab004 (Task3)" src="https://github.com/user-attachments/assets/55132c37-f0ca-455c-9d95-0c83d5edceb1" />
     
   - tarea 4
     <img width="914" height="287" alt="Lab004 (Task4)" src="https://github.com/user-attachments/assets/0d6f75d3-8bf9-4322-be0a-878cd4d333f0" />

   - tarea 5
     <img width="902" height="95" alt="Lab004 (Task5)" src="https://github.com/user-attachments/assets/e2ed5715-9a47-4817-ba74-ce197d7bc0de" />
