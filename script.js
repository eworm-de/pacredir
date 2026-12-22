/* javascript for pacredir */

/* extract body from document */
function getBody(doc) {
	var newdoc = new DOMParser().parseFromString(doc, "text/html");
	return newdoc.body;
}

/* reload the body */
function reload() {
	var xhr = new XMLHttpRequest();
	xhr.onreadystatechange = function() {
		if (xhr.readyState < 4)
			return;

		if (xhr.status != 200) {
			document.getElementById('stale').style.display = 'block';
			return;
		}

		document.body.replaceWith(getBody(xhr.responseText));
	};

	xhr.open("GET", "", true);
	xhr.send(null);
}
