// Remova as linhas 'import' que causam o erro
// import { initializeApp } from "firebase/app";
// import { getDatabase, ref, onValue } from "firebase/database";

// Sua configuração do Firebase (a que você enviou)
const firebaseConfig = {
  apiKey: "AIzaSyBhs3c_xkaEVOJGm2VKr5JxNVm-pSQCgF0",
  authDomain: "gerenciador-de-baia.firebaseapp.com",
  projectId: "gerenciador-de-baia",
  storageBucket: "gerenciador-de-baia.firebasestorage.app",
  messagingSenderId: "471783560260",
  appId: "1:471783560260:web:ac39b495daed84c8d11811",
  measurementId: "G-9BZGD8SNPJ"
};

// Inicializa o Firebase
const app = firebase.initializeApp(firebaseConfig);

// Conecta ao Realtime Database
const database = app.database();

// Cria uma referência para o nó 'mesas' no seu banco de dados
const mesasRef = database.ref('mesas');

// 'onValue' é um listener que lê os dados e escuta por mudanças em tempo real
mesasRef.on('value', (snapshot) => {
    const mesas = snapshot.val();

    for (const mesaId in mesas) {
        if (Object.hasOwnProperty.call(mesas, mesaId)) {
            const mesaStatus = mesas[mesaId].status;
            const mesaElement = document.getElementById(mesaId);

            if (mesaElement) {
                const mesaDiv = mesaElement.querySelector('.mesa');
                const cadeiraSupDiv = mesaElement.querySelector('.cadeira-sup');
                const cadeiraInfDiv = mesaElement.querySelector('.cadeira-inf');

                mesaDiv.classList.remove('default', 'livre', 'ocupado');
                if (cadeiraSupDiv) cadeiraSupDiv.classList.remove('default', 'livre', 'ocupado');
                if (cadeiraInfDiv) cadeiraInfDiv.classList.remove('default', 'livre', 'ocupado');

                // AQUI: Certifique-se de que os status no Firebase correspondem a esta lógica
                if (mesaStatus === 'livre') { // Exemplo: se o Firebase tiver o status "livre"
                    mesaDiv.classList.add('livre');
                    if (cadeiraSupDiv) cadeiraSupDiv.classList.add('livre');
                    if (cadeiraInfDiv) cadeiraInfDiv.classList.add('livre');
                } else if (mesaStatus === 'default') {
                    mesaDiv.classList.add('default');
                    if (cadeiraSupDiv) cadeiraSupDiv.classList.add('default');
                    if (cadeiraInfDiv) cadeiraInfDiv.classList.add('default');
                } else if (mesaStatus === 'ocupado') {
                    mesaDiv.classList.add('ocupado');
                    if (cadeiraSupDiv) cadeiraSupDiv.classList.add('ocupado');
                    if (cadeiraInfDiv) cadeiraInfDiv.classList.add('ocupado');
                }
            }
        }
    }
});