(function () {
	
	function hashCode(s) {
		let h;
		for(let i = 0; i < s.length; i++) 
			h = Math.imul(31, h) + s.charCodeAt(i) | 0;

		return "h" + h;
	}
	
	const ANSWERS = document.querySelector(".answer");
	
	const USER_NAME = document.querySelector("span .usertext").innerHTML;
	const DISCIPLINE = document.querySelector(".page-header-headings > h1").innerHTML;
	const QUESTION_TEXT = document.querySelector(".qtext").innerHTML;
	const ANSWERS_TEXT = 
		[...ANSWERS.querySelectorAll("div > label > div")]
			.map(el => el.innerHTML);
			
	const selected = {
		answer : new Set(),
		sured : new Set()
	};
	
	const INPUTS = ANSWERS.querySelectorAll("div > input:not([type='hidden'])");
	const ANSWERS_TYPE = INPUTS[0].type;
	
	//Добавление кнопки уверенности в ответе
	INPUTS.forEach(
		(inp) => {
			const div = document.createElement("div");
			const label = document.createElement("label");
			const input = document.createElement("input");
			const stat_div = document.createElement("div");
			const variable = inp.parentElement.querySelector("label > div").innerHTML;
			const id = inp.parentElement.querySelector("label > span").innerHTML[0];
			
			input.type = "checkbox";
			input.id = id;
			
			input.addEventListener("click", 
				() => {
					if (input.checked)
						selected.sured.add(variable);
					else 
						selected.sured.delete(variable);
					
					console.log(selected);
				}
			);
			
			label.htmlFor = id;
			label.append(document.createTextNode("✔"));
			
			stat_div.classList.add("stat");
			stat_div.style['min-width'] = '100px';
			stat_div.style['text-align'] = 'center';
			stat_div.style['font-weight'] = 'bold';
			stat_div.style['color'] = "black";
			
			div.append(input);
			div.append(label);
			div.append(stat_div);
			
			div.style.display = "flex";
			
			inp.parentElement.append(div);
		}
	);
	
	//Инициализация обработчиков нажатий на ответ
	INPUTS.forEach(
		inp => {
			switch (ANSWERS_TYPE) 
			{
				case "radio" : 
					inp.addEventListener("click", 
						() => {
							const label_text = ANSWERS.querySelector(`[for="${inp.id}"] > div`).innerHTML;
							selected.answer.clear();
							selected.answer.add(label_text);
							console.log(selected);
						}
					);
					break;
				case "checkbox" :
					inp.addEventListener("click", 
						() => {
							const label_text = ANSWERS.querySelector(`[for="${inp.id}"] > div`).innerHTML;
							if (inp.checked)
								selected.answer.add(label_text);
							else
								selected.answer.delete(label_text);
							console.log(selected);
						}
					);
					break;
				default : 
					console.log( "PARSE ERROR" );
			}
		}
	);
	
	// console.log("DISCIPLINE = " + DISCIPLINE + " " + hashCode(DISCIPLINE));
	// console.log("USER_NAME = " + USER_NAME + " " + hashCode(USER_NAME));
	// console.log("QUESTION_TEXT = " + QUESTION_TEXT + " " + hashCode(QUESTION_TEXT));
	// for (let a in ANSWERS_TEXT)
		// console.log("ANSWERS_TEXT[a] = " + ANSWERS_TEXT[a] + " " + hashCode(ANSWERS_TEXT[a]));
	
	const firebaseConfig = {
		apiKey: "AIzaSyAZu4AFZpXb74aepjDMZ6h3baDjQ0OTIL0",
		authDomain: "project-f05d1.firebaseapp.com",
		databaseURL: "https://project-f05d1-default-rtdb.europe-west1.firebasedatabase.app",
		projectId: "project-f05d1",
		storageBucket: "project-f05d1.appspot.com",
		messagingSenderId: "459702338166",
		appId: "1:459702338166:web:5d3286644cddf6b74d9557",
		measurementId: "G-2P9B836X5F"
	};
	
	firebase.initializeApp(firebaseConfig);
	
	
	const root = firebase.database().ref(`disciplines/${hashCode(DISCIPLINE)}/${hashCode(QUESTION_TEXT)}`);
	
	//Установка значений инпутов в соответствии с БД 
	firebase.database()
		.ref(`users/${hashCode(USER_NAME)}/${hashCode(DISCIPLINE)}/${hashCode(QUESTION_TEXT)}`)
		.once("value", (snapshot) => {
			INPUTS.forEach(
				(input) => {
					
					const answerText = input.parentElement.querySelector("label > div").innerHTML;
					const hashAnswer = hashCode(answerText);
					const sure = input.parentElement.querySelector("div > input[type='checkbox']");
					
					if (snapshot.child(hashAnswer).exists())
					{
						let val = snapshot.child(hashAnswer).val();
						
						switch (val) {
							case "red" : 
							{
								selected.sured.add(answerText);
								//input.checked = false;
								sure.checked = true;
								break;
							}
							case "yellow" : 
							{
								selected.answer.add(answerText);
								//input.checked = true;
								sure.checked = false;
								break;
							}
							case "green" : 
							{
								selected.sured.add(answerText);
								selected.answer.add(answerText);
								//input.checked = true;
								sure.checked = true;
								break;
							}
						}
					}
				}
			);
		});
	
	//Инициализация обработки обновления данных 
	INPUTS.forEach( 
		(inp) => {
			const label = inp.parentElement.querySelector("label");
			const answer_text = label.querySelector("div").innerHTML;
			root.child( hashCode(answer_text) )
				.on("value",
					(value) => {
						const stat = inp.parentElement.querySelector(".stat");
						const data = value.val();
						//console.log(data);
						if (data)
						{
							let yellow = data['yellow'],
								red = data['red'],
								green = data['green'],
								total = yellow + red + green;
							
							stat.style.background = `linear-gradient(90deg, red 0%, red ${red/total * 100}%, yellow ${red/total * 100}%, yellow ${(red+yellow)/total * 100}%, green ${(red+yellow) / total * 100}%, green 100%)`;
							stat.innerHTML = `(${red}/ ${yellow}/ ${green})`;
						}								
					}
				);
		}
	);
	
	
	//Отправка данных на сервер 
	const sendData = () =>			
	{
		const user_ref = firebase.database().ref(`users/${hashCode(USER_NAME)}/${hashCode(DISCIPLINE)}/${hashCode(QUESTION_TEXT)}`);
		const question_ref = firebase.database().ref(`disciplines/${hashCode(DISCIPLINE)}/${hashCode(QUESTION_TEXT)}`);
		
		//Получение прошлых данных с сервера
		user_ref.once("value", 
			(snapshot) => {
				
				//Формирования данных, полученных с сервера
				let user_data = ANSWERS_TEXT.reduce(
					(acc, answer) => 
					{
						const hashAnswer = hashCode(answer);
						if (snapshot.child(hashAnswer).exists())
							acc[hashAnswer] = snapshot.child(hashAnswer).val();
						return acc;
					}
					, {}
				);
				
				//console.log("userData");
				//console.log(user_data);
				
				//Формирование локальных данных
				let new_user_data = ANSWERS_TEXT.reduce(
					(acc, answer) => {
						const hashAnswer = hashCode(answer);
						if (selected.answer.has(answer) && selected.sured.has(answer))
							acc[hashAnswer] = "green";
						else if (selected.answer.has(answer))
							acc[hashAnswer] = "yellow";
						else if (selected.sured.has(answer))
							acc[hashAnswer] = "red";
						return acc;
					}
					, {}
				);
				
				//console.log("formatedData");
				//console.log(new_user_data);
				
				//Проверка, не изменился ли выбор пользователя.
				if (user_data == new_user_data) return;
				
				//Вычисляем разницу между данными
				const diff = ANSWERS_TEXT
					.map(el => hashCode(el))
					.reduce(
						(acc, el) => {
							acc[el] = {
								red : 0, 
								yellow : 0,
								green: 0
							};
							
							if ( (user_data != null) && user_data.hasOwnProperty(el) && new_user_data.hasOwnProperty(el) ) 
							{
								if ( user_data[el] != new_user_data[el] )
								{
									acc[el][user_data[el]] = -1;
									acc[el][new_user_data[el]] = 1;
								}
							}
							else if ( (user_data != null) && user_data.hasOwnProperty(el) ) 
							{
								acc[el][user_data[el]] = -1;
							}
							else if ( new_user_data.hasOwnProperty(el) )
							{
								acc[el][new_user_data[el]] = 1;
							}
							
							return acc;
						}, {}
					);
					
				//Устанавливаем новые/обновляем значения в пользователе
				ANSWERS_TEXT
					.map(el => hashCode(el))
					.forEach(
						(el) => {
							if ( (user_data != null) && user_data.hasOwnProperty(el) && new_user_data.hasOwnProperty(el) ) 
							{
								if ( user_data[el] != new_user_data[el] )
									user_ref.child(el).set(new_user_data[el]);
							}
							else if ( (user_data != null) && user_data.hasOwnProperty(el) ) 
								user_ref.child(el).remove();
							
							else if ( new_user_data.hasOwnProperty(el) ) 
								user_ref.child(el).set(new_user_data[el]);
						}
					);
				//Обновляем значения счетчиков в ответах.
				ANSWERS_TEXT
					.map( el => hashCode(el))
					.forEach(
						(answer) => {
							const answer_in_bd = question_ref.child(answer);
							let data = null;
							answer_in_bd.once("value", (snapshot) => data = snapshot.val());
							//console.log(data);
							//console.log(diff);
							if (!data)
								data = {
									green : 0,
									yellow : 0,
									red : 0
								};
							answer_in_bd.set({
								green: data.green + diff[answer].green,
								yellow: data.yellow + diff[answer].yellow,
								red : data.red + diff[answer].red
							});
						}
					);
			}
		);
			
	};
	
	//Прикрепление отправки ответа на кнопки переключений вопросов
	const qbuttons = document.querySelector(".qn_buttons").querySelectorAll(".qnbutton");
	const next = document.querySelector(".mod_quiz-next-nav");
	const prev = document.querySelector(".mod_quiz-prev-nav");
	
	if (qbuttons)
		qbuttons.forEach(
			(b) => b.addEventListener("click", sendData)
		);
	
	if(next)
		next.addEventListener("click", sendData);
	if (prev)
		prev.addEventListener("click", sendData);
	
	var a = document.createElement('a');
	a.addEventListener("click", sendData);
	a.appendChild(document.createTextNode("Запушить ответы"));
	a.href = "#";
	
	ANSWERS.append(a);
		
	
})();