# Arquitectura funcional de vMAR.Opt

## Responsabilidades

| Componente | Responsabilidad pertinente | Relación con OPT-H01 |
|---|---|---|
| vMAR.NumAlg | Vectores y operaciones algebraicas numéricas | Dependencia C fijada; se usan producto punto y norma infinito. |
| vMAR.EQUDIF | Formalización de sistemas de estado y entradas | Puede describir modelos sobre los que se formule una optimización; no es dependencia del hito. |
| vMAR | Integración de campos diferenciales | Opt no integra campos ni duplica integradores. |
| vMAR.CtrlMov | Selección de tarea, referencia y ley de control | Puede consumir soluciones de optimización cuando el contrato futuro lo justifique; no se requiere aquí. |
| vMAR.Contact | Contacto, fricción, impulsos y complementariedad | Debe conservar la propiedad de estos problemas; no se implementan en OPT-H01. |
| vMAR.Hybrid | Modos, guardas, eventos y reinicios | Opt no administra transiciones híbridas. |
| vMAR.DinDifMBody | Dinámica directa/inversa y entradas por etapa aceptadas | Puede suministrar evaluaciones del modelo si se solicita; no se exige para compilar Opt. |
| Motores especializados | Capacidades de dominio y sus adaptadores | Solo se considerarían ante una necesidad de consumidor demostrada. |

## Diagrama de contexto

```mermaid
flowchart TD
    NA["NumAlg: álgebra numérica"] --> OPT["Opt: problema, restricciones de caja y método"]
    EQ["EQUDIF: sistemas y entradas"] -. formulación de algunos problemas .-> OPT
    DYN["DinDifMBody: dinámica"] -. evaluación del modelo si aplica .-> OPT
    OPT --> USER["Consumidor: aporta objetivo, gradiente, cotas y datos"]
    OPT -. resultado de optimización .-> CTRL["CtrlMov: posible consumidor futuro"]
    OPT -. problemas específicos fuera de H01 .-> CONTACT["Contact"]
    OPT -. problemas específicos fuera de H01 .-> HYBRID["Hybrid"]
```

Las líneas discontinuas son relaciones conceptuales, no `find_package` ni dependencias obligatorias. En OPT-H01, el consumidor aporta el objetivo y gradiente; NumAlg aporta primitivas vectoriales usadas internamente.

## Referencias del ecosistema

Las fuentes rectoras revisadas son `08-Plan_Maestro_vMAR_MP-F0-E_EC_MP-F1-Final_NumAlg_1.2.0.docx` y `07-Directiva_Escalabilidad_Funcional_vMAR_DEH_1.0.docx`, adjuntos al proyecto. El repositorio público de Opt es [RubenMoreValencia/vMAR.Opt](https://github.com/RubenMoreValencia/vMAR.Opt). Su existencia no implica que tenga un release o una etiqueta de versión.

Enlaces de otros repositorios del ecosistema, sin implicar aceptación ni fijación de versión:

- [vMAR](https://github.com/RubenMoreValencia/vMAR)
- [vMAR.NumAlg](https://github.com/RubenMoreValencia/vMAR.NumAlg)
- [vMAR.EQUDIF](https://github.com/RubenMoreValencia/vMAR.EQUDIF)
- vMAR.CtrlMov — componente relacionado; se cita como posible consumidor, no como dependencia de OPT-H01.

Contact y Hybrid se muestran por responsabilidad funcional en el diagrama. No se les atribuyen repositorios, versiones ni dependencias de compilación en este documento.
