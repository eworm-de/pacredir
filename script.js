/* javascript for pacredir */

/* reload the inner html */
function reload() {
	var xhr = new XMLHttpRequest();
	xhr.onreadystatechange = function() {
		if (xhr.readyState < 4)
			return;

		if (xhr.status != 200) {
			document.getElementById('stale').style.display = 'block';
			return;
		}

		var newdoc = new DOMParser().parseFromString(xhr.responseText, "text/html");
		document.body.innerHTML = newdoc.body.innerHTML;
	};

	xhr.open("GET", "", true);
	xhr.send(null);
}
