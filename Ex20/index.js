"use strict";

function resumirValores(valores) {
  if (!Array.isArray(valores) || valores.length === 0) {
    throw new Error("A lista de valores nao pode estar vazia.");
  }

  for (const item of valores) {
    if (typeof item !== "number" || Number.isNaN(item)) {
      throw new Error("Todos os elementos devem ser numeros validos.");
    }
  }

  let soma = 0;
  let menor = valores[0];
  let maior = valores[0];

  for (const v of valores) {
    soma += v;
    if (v < menor) menor = v;
    if (v > maior) maior = v;
  }

  const media = soma / valores.length;
  return {
    quantidade: valores.length,
    soma,
    media,
    menor,
    maior,
  };
}

function rodarTestes() {
  console.log("--- Testes Exercicio 20 (Resumo Estatistico - Node.js) ---");

  const t1 = resumirValores([100, 250, 150]);
  console.log(
    `[Valida] [100, 250, 150] -> soma=${t1.soma}, media=${t1.media}, menor=${t1.menor}, maior=${t1.maior}`
  );

  const t2 = resumirValores([42]);
  console.log(
    `[Fronteira 1 item] [42] -> soma=${t2.soma}, media=${t2.media}, menor=${t2.menor}, maior=${t2.maior}`
  );

  try {
    resumirValores([]);
  } catch (err) {
    console.log(`[Invalida lista vazia] Erro tratado -> ${err.message}`);
  }
}

async function executarInterativo() {
  const readline = require("node:readline/promises");
  const { stdin: input, stdout: output } = require("node:process");
  const rl = readline.createInterface({ input, output });

  try {
    const raw = await rl.question(
      "Digite os numeros separados por virgula (ex: 10, 20, 30): "
    );
    const partes = raw
      .split(",")
      .map((s) => s.trim())
      .filter((s) => s.length > 0);

    if (partes.length === 0) {
      console.log("Erro: nenhum numero informado.");
      return;
    }

    const numeros = partes.map((p) => Number(p));
    const resumo = resumirValores(numeros);

    console.log(
      `Qtd: ${resumo.quantidade} | Soma: ${resumo.soma} | Media: ${resumo.media} | Menor: ${resumo.menor} | Maior: ${resumo.maior}`
    );
  } catch (err) {
    console.log(`Erro: ${err.message}`);
  } finally {
    rl.close();
  }
}

if (process.argv.includes("--test")) {
  rodarTestes();
} else {
  executarInterativo();
}