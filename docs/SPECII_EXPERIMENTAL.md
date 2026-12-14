# GT4R Spec II Experimental 1

Edición Android experimental para probar Gran Turismo 4 Spec II 1.10 Full, aplicado a una imagen de GT4 Online Public Beta NTSC (SCUS-97436). La aplicación de depuración se instala con el identificador `org.gt4revisited.gt4r.specii.debug` y usa sus propias partidas.

El flujo **Compilar GT4R Spec II para Android** se ejecuta con un push a `gt4r-specii-build`. El artefacto `gt4r-specii-android` contiene el APK de depuración y su suma SHA-256. Para compilar localmente con el SDK, JDK 21 y el motor compartido inicializado, ejecuta `sh tools/specii/build-android.sh`.

Al terminar la compilación, abre el último trabajo exitoso en Actions y descarga el artefacto `gt4r-specii-android`. El ZIP del artefacto contiene `gt4r-specii-exp1.apk` y `SHA256SUMS`.

La edición procede del [prototipo de aozerbe](https://github.com/matt-pulsipher/GT4-revisited/pull/332), fijado en `2976de84014c1d14ed96a0344325d4bc6e16f6d6`. El autor reportó arranque, carreras y premios en Linux. Esta rama agrega identidad propia, selección de disco para el perfil experimental, una prueba sintética de identificación y un flujo de compilación de Android.

## Cámara interior

Activa **Interior Camera** en las opciones de Spec II. En pista, pulsa el botón asignado a cambiar de vista hasta llegar a la cámara interior. Se añade al ciclo de cámaras y muestra la geometría del auto desde el punto de vista interior. El detalle visible depende del modelo del auto.

La cámara usa el interruptor que Spec II guarda en sus propios ajustes. La coincidencia visual con Spec II y el funcionamiento en un teléfono requieren una prueba en pista con la ISO parcheada.

[Instrucciones oficiales para aplicar el parche de Spec II](https://www.theadmiester.co.uk/specii/install.html)
