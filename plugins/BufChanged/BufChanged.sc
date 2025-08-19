BufChanged : UGen {
	*kr { |bufnum|
		^this.multiNew('control', bufnum);
	}
	checkInputs {
		/* TODO */
		^this.checkValidInputs;
	}
}
